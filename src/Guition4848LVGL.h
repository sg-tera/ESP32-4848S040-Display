#pragma once
#include "Guition4848.h"
#include "Guition4848Touch.h"
#include <lvgl.h>

#if LVGL_VERSION_MAJOR != 8 || LV_COLOR_DEPTH != 16 || LV_COLOR_16_SWAP != 0
#error "Use LVGL 8.3.9 with RGB565 and LV_COLOR_16_SWAP 0."
#endif

namespace Guition4848LVGL {
inline Guition4848Touch &touch() {
  static Guition4848Touch device;
  return device;
}
inline void flushDisplay(lv_disp_drv_t *driver, const lv_area_t *area, lv_color_t *colors) {
  Guition4848::display().draw16bitRGBBitmap(area->x1, area->y1,
      reinterpret_cast<uint16_t *>(colors), area->x2 - area->x1 + 1, area->y2 - area->y1 + 1);
  lv_disp_flush_ready(driver);
}
inline void readTouch(lv_indev_drv_t *, lv_indev_data_t *data) {
  auto &device = touch();
  device.poll();
  data->state = device.pressed ? LV_INDEV_STATE_PR : LV_INDEV_STATE_REL;
  data->point.x = device.x;
  data->point.y = device.y;
}
// Initialize once. A missing GT911 still permits display-only use.
inline bool begin(bool enableTouch = true) {
  static bool started = false;
  if (started) return true;
  if (!Guition4848::begin()) return false;
  static lv_disp_draw_buf_t buffer;
  static lv_disp_drv_t display;
  static lv_indev_drv_t input;
  static lv_color_t pixels[480 * 30];
  lv_init();
  lv_disp_draw_buf_init(&buffer, pixels, nullptr, 480 * 30);
  lv_disp_drv_init(&display);
  display.hor_res = 480;
  display.ver_res = 480;
  display.flush_cb = flushDisplay;
  display.draw_buf = &buffer;
  if (!lv_disp_drv_register(&display)) return false;
  if (enableTouch && touch().begin()) {
    lv_indev_drv_init(&input);
    input.type = LV_INDEV_TYPE_POINTER;
    input.read_cb = readTouch;
    if (!lv_indev_drv_register(&input)) return false;
  }
  started = true;
  return true;
}

inline void update() {
#if !LV_TICK_CUSTOM
  static uint32_t last = millis();
  const uint32_t now = millis();
  lv_tick_inc(now - last);
  last = now;
#endif
  lv_timer_handler();
  delay(5);
}
}
