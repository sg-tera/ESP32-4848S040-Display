#pragma once
#include <Arduino.h>
#include <Wire.h>

// GT911 polling, rotation 0. No reset/INT pins are connected on this board.
// Reads coordinates and acknowledges reports; does not rewrite panel config.
class Guition4848Touch {
public:
  bool swapXY = false, mirrorX = false, mirrorY = false;
  bool pressed = false;
  uint16_t x = 0, y = 0, rawX = 0, rawY = 0;
  uint32_t errors = 0;
  uint8_t address = 0;

  bool begin() {
    Wire.begin(19, 45, 100000);
    Wire.setTimeOut(25);
    delay(100);
    for (uint8_t candidate : {uint8_t(0x5D), uint8_t(0x14)}) {
      address = candidate;
      uint8_t id[4];
      if (readReg(0x8140, id, sizeof(id)) &&
          id[0] == '9' && id[1] == '1' && id[2] == '1') {
        uint8_t resolution[4];
        if (readReg(0x8048, resolution, 4)) {
          uint16_t w = resolution[0] | (resolution[1] << 8);
          uint16_t h = resolution[2] | (resolution[3] << 8);
          if (w > 1 && h > 1) { rawWidth = w; rawHeight = h; }
        }
        Serial.printf("GT911 address=0x%02X raw=%ux%u\n", address, rawWidth, rawHeight);
        return true;
      }
    }
    address = 0;
    return false;
  }

  void poll() {
    if (!address) { pressed = false; return; }
    uint8_t status;
    if (!readReg(0x814E, &status, 1)) { ++errors; pressed = false; return; }
    if (!(status & 0x80)) {
      if (millis() - lastReport > 250) pressed = false;
      return;
    }
    lastReport = millis();
    const uint8_t count = status & 0x0F;
    uint8_t point[8];
    const bool valid = count > 0 && count <= 5 && readReg(0x814F, point, 8);
    if (!writeReg(0x814E, 0)) { ++errors; pressed = false; return; }
    if (count > 5 || (count > 0 && !valid)) ++errors;
    pressed = valid;
    if (!valid) return;
    rawX = point[1] | (point[2] << 8);
    rawY = point[3] | (point[4] << 8);
    x = min(uint32_t(479), uint32_t(rawX) * 479 / (rawWidth - 1));
    y = min(uint32_t(479), uint32_t(rawY) * 479 / (rawHeight - 1));
    if (swapXY) { uint16_t tmp = x; x = y; y = tmp; }
    if (mirrorX) x = 479 - x;
    if (mirrorY) y = 479 - y;
  }

private:
  uint16_t rawWidth = 480, rawHeight = 480;
  uint32_t lastReport = 0;
  bool readReg(uint16_t reg, uint8_t *dst, size_t len) {
    Wire.beginTransmission(address);
    Wire.write(uint8_t(reg >> 8)); Wire.write(uint8_t(reg));
    if (Wire.endTransmission(false) != 0) return false;
    if (Wire.requestFrom(address, len) != len) {
      while (Wire.available()) Wire.read();
      return false;
    }
    for (size_t i = 0; i < len; ++i) dst[i] = Wire.read();
    return true;
  }
  bool writeReg(uint16_t reg, uint8_t value) {
    Wire.beginTransmission(address);
    Wire.write(uint8_t(reg >> 8)); Wire.write(uint8_t(reg)); Wire.write(value);
    return Wire.endTransmission() == 0;
  }
};
