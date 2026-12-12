#pragma once
#include <Arduino.h>
#include <esp_arduino_version.h>

#if !defined(CONFIG_IDF_TARGET_ESP32S3) || !CONFIG_IDF_TARGET_ESP32S3
#error "Select ESP32S3 Dev Module with OPI PSRAM."
#elif ESP_ARDUINO_VERSION_MAJOR >= 3
#error "This kit requires esp32 by Espressif Systems 2.0.17 + GFX Library for Arduino 1.4.9. In Arduino IDE Boards Manager, select esp32 version 2.0.17 (not 3.x)."
#else
#include <Arduino_GFX_Library.h>

// Target: JCZN/GUITION ESP32-4848S040, ST7701, 480x480.
// Target library: GFX Library for Arduino 1.4.9; ESP32 core 2.0.17.
// Include this same configuration in every translation unit.
#ifndef GUITION4848_PCLK_HZ
#define GUITION4848_PCLK_HZ 8000000L
#endif
#ifndef GUITION4848_PCLK_ACTIVE_NEG
#define GUITION4848_PCLK_ACTIVE_NEG 0
#endif

namespace Guition4848 {
constexpr int width = 480;
constexpr int height = 480;
constexpr int backlightPin = 38;

inline Arduino_SWSPI &controlBus() {
  static Arduino_SWSPI bus(GFX_NOT_DEFINED, 39, 48, 47, GFX_NOT_DEFINED);
  return bus;
}

inline Arduino_RGB_Display &display() {
  static Arduino_ESP32RGBPanel panel(
      18, 17, 16, 21,                    // DE, VSYNC, HSYNC, PCLK
      11, 12, 13, 14, 0,                 // R0..R4
      8, 20, 3, 46, 9, 10,               // G0..G5
      4, 5, 6, 7, 15,                    // B0..B4
      1, 10, 8, 50,                     // HSYNC polarity/front/pulse/back
      1, 10, 8, 20,                     // VSYNC polarity/front/pulse/back
      GUITION4848_PCLK_ACTIVE_NEG,
      GUITION4848_PCLK_HZ, false, 0, 0);
  // Use the board-specific table, NOT the generic type1 table.
  // type9 sets bank 0 register CD=00 and does not enable inversion.
  static Arduino_RGB_Display gfx(
      width, height, &panel, 0, true,
      &controlBus(), GFX_NOT_DEFINED,
      st7701_type9_init_operations, sizeof(st7701_type9_init_operations));
  return gfx;
}

// Arduino_RGB_Display does not implement ST7701 inversion itself.
// Send DCS commands through the control bus after selecting command bank 0.
inline void setInverted(bool enabled) {
  const uint8_t ops[] = {
      BEGIN_WRITE, WRITE_COMMAND_8, 0xFF,
      WRITE_BYTES, 5, 0x77, 0x01, 0x00, 0x00, 0x00,
      WRITE_COMMAND_8, static_cast<uint8_t>(enabled ? 0x21 : 0x20), END_WRITE};
  controlBus().batchOperation(ops, sizeof(ops));
}

inline bool begin(uint8_t rotation = 0) {
  static bool initialized = false;
  if (initialized) return true;
  pinMode(backlightPin, OUTPUT);
  digitalWrite(backlightPin, LOW);
  if (!psramFound()) return false;
  if (!display().begin()) return false;
  setInverted(false);                 // Explicit normal polarity, even after reboot.
  display().setRotation(rotation & 3);
  display().fillScreen(0x0000);
  digitalWrite(backlightPin, HIGH);
  initialized = true;
  return true;
}
} // namespace Guition4848
#endif
