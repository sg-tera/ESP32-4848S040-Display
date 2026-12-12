#include "Guition4848.h"

void drawTestPattern() {
  auto &g = Guition4848::display();
  g.fillScreen(0x0000);
  const uint16_t colors[] = {0x0000, 0xFFFF, 0xF800, 0x07E0, 0x001F, 0xFFE0, 0x07FF, 0xF81F};
  const char *names[] = {"BLACK", "WHITE", "RED", "GREEN", "BLUE", "YELLOW", "CYAN", "MAGENTA"};
  g.setTextSize(1);
  for (int i = 0; i < 8; ++i) {
    g.fillRect(i * 60, 0, 60, 100, colors[i]);
    g.setTextColor(0xFFFF, 0x0000);
    g.setCursor(i * 60 + 3, 105);
    g.print(names[i]);
  }
  // Grey steps must remain neutral, increasing from black to white.
  for (int i = 0; i < 32; ++i) {
    uint8_t v = i * 255 / 31;
    uint16_t c = ((v >> 3) << 11) | ((v >> 2) << 5) | (v >> 3);
    g.fillRect(i * 15, 125, 15, 50, c);
  }
  g.setTextSize(2);
  g.setCursor(12, 190);
  g.println("ESP32-4848S040 / TYPE9");
  g.setCursor(12, 216);
  g.print("PCLK: "); g.print(GUITION4848_PCLK_HZ / 1000000); g.print(" MHz");
  g.setTextSize(3);
  g.setCursor(12, 246);
  g.print("Aa0123456789");
  // One-pixel stripes: left vertical, right horizontal.
  for (int x = 10; x < 230; x += 2) g.drawFastVLine(x, 290, 95, 0xFFFF);
  for (int y = 290; y < 385; y += 2) g.drawFastHLine(250, y, 220, 0xFFFF);
  g.drawRect(0, 0, 480, 480, 0xFFFF);
  g.setTextSize(2);
  g.setCursor(12, 410);
  g.print("Serial: n=normal i=invert");
  g.setCursor(12, 438);
  g.print("Static test / no LVGL");
}

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.printf("PSRAM: %u bytes\n", ESP.getPsramSize());
  if (!Guition4848::begin()) {
    Serial.println("Display init failed. Check ESP32S3 board and OPI PSRAM.");
    while (true) delay(1000);
  }
  drawTestPattern();
  Serial.println("Pattern ready. n=normal, i=inverted, t=redraw.");
}

void loop() {
  if (Serial.available()) {
    const char c = Serial.read();
    if (c == 'n' || c == 'i') {
      Guition4848::setInverted(c == 'i');
      Serial.println(c == 'i' ? "Inverted" : "Normal");
    }
    if (c == 't') drawTestPattern();
  }
  delay(10);
}
