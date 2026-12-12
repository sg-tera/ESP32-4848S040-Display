#include <Guition4848.h>
#include <Guition4848Touch.h>

Guition4848Touch touch;

void setup() {
  Serial.begin(115200);
  if (!Guition4848::begin()) {
    Serial.println("Display init failed");
    while (true) delay(1000);
  }
  auto &g = Guition4848::display();
  g.setTextColor(0xFFFF);
  g.setTextSize(2);
  g.setCursor(20, 20);
  if (!touch.begin()) {
    g.print("GT911 not found");
    while (true) delay(1000);
  }
  g.print("Draw below. Tap here to clear.");
}

void loop() {
  touch.poll();
  if (touch.pressed) {
    auto &g = Guition4848::display();
    if (touch.y < 50) g.fillRect(0, 50, 480, 430, 0);
    else if (touch.y >= 54) g.fillCircle(touch.x, touch.y, 4, 0x07FF);
  }
  delay(15);
}
