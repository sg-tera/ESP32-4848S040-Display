#include <Guition4848LVGL.h>

void setup() {
  Serial.begin(115200);
  if (!Guition4848LVGL::begin(false)) {
    Serial.println("Display or LVGL init failed");
    while (true) delay(1000);
  }
  auto *label = lv_label_create(lv_scr_act());
  lv_label_set_text(label, "Hello, LVGL!");
  lv_obj_center(label);
}

void loop() { Guition4848LVGL::update(); }
