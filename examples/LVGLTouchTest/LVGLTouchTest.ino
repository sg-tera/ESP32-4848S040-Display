#include <Guition4848LVGL.h>

static auto &touch = Guition4848LVGL::touch();
static lv_obj_t *countLabel, *sliderLabel, *infoLabel, *clockLabel;
static uint32_t taps = 0;
static bool touchFound = false;

static void onTap(lv_event_t *) {
  lv_label_set_text_fmt(countLabel, "Taps: %lu", static_cast<unsigned long>(++taps));
  Serial.printf("Button clicked: %lu\n", static_cast<unsigned long>(taps));
}

static void onCorner(lv_event_t *event) {
  auto *button = lv_event_get_target(event);
  lv_obj_set_style_bg_color(button, lv_color_hex(0x16835D), LV_PART_MAIN);
  Serial.println("Corner clicked");
}

static void onSlider(lv_event_t *event) {
  lv_label_set_text_fmt(sliderLabel, "Slider: %d", int(lv_slider_get_value(lv_event_get_target(event))));
}

static lv_obj_t *labelAt(lv_obj_t *parent, const char *text, int x, int y) {
  auto *label = lv_label_create(parent);
  lv_label_set_text(label, text);
  lv_obj_set_pos(label, x, y);
  return label;
}

static void updateInfo(lv_timer_t *) {
  lv_label_set_text_fmt(clockLabel, "Running: %lu s", static_cast<unsigned long>(millis() / 1000));
  if (touchFound) {
    lv_label_set_text_fmt(infoLabel, "%s x=%u y=%u\nI2C errors: %lu",
        touch.pressed ? "DOWN" : "UP", touch.x, touch.y, static_cast<unsigned long>(touch.errors));
  } else {
    lv_label_set_text(infoLabel, "GT911 NOT FOUND\nSee serial output");
  }
}

static void buildUI() {
  auto *screen = lv_scr_act();
  lv_obj_clear_flag(screen, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_set_style_bg_color(screen, lv_color_hex(0x121C2D), 0);
  lv_obj_set_style_text_color(screen, lv_color_white(), 0);
  labelAt(screen, "LVGL + TOUCH TEST", 122, 18);
  clockLabel = labelAt(screen, "Running: 0 s", 155, 55);
  const uint32_t colors[] = {0xFF0000, 0x00FF00, 0x0000FF, 0xFFFFFF};
  for (int i = 0; i < 4; ++i) {
    auto *block = lv_obj_create(screen);
    lv_obj_set_pos(block, 30 + 105 * i, 94); lv_obj_set_size(block, 105, 32);
    lv_obj_set_style_bg_color(block, lv_color_hex(colors[i]), 0);
    lv_obj_set_style_radius(block, 0, 0); lv_obj_set_style_border_width(block, 0, 0);
    lv_obj_clear_flag(block, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
  }
  auto *button = lv_btn_create(screen);
  lv_obj_set_pos(button, 120, 145); lv_obj_set_size(button, 240, 76);
  lv_obj_add_event_cb(button, onTap, LV_EVENT_CLICKED, nullptr);
  countLabel = lv_label_create(button);
  lv_label_set_text(countLabel, "Taps: 0"); lv_obj_center(countLabel);
  lv_obj_set_style_text_font(countLabel, &lv_font_montserrat_28, 0);
  sliderLabel = labelAt(screen, "Slider: 50", 185, 242);
  auto *slider = lv_slider_create(screen);
  lv_obj_set_pos(slider, 65, 290); lv_obj_set_size(slider, 350, 20);
  lv_slider_set_range(slider, 0, 100); lv_slider_set_value(slider, 50, LV_ANIM_OFF);
  lv_obj_add_event_cb(slider, onSlider, LV_EVENT_VALUE_CHANGED, nullptr);
  infoLabel = labelAt(screen, "Touch to test", 105, 345);
  const char *names[] = {"TL", "TR", "BL", "BR"};
  for (int i = 0; i < 4; ++i) {
    auto *corner = lv_btn_create(screen);
    lv_obj_set_pos(corner, (i & 1) ? 410 : 8, (i & 2) ? 416 : 8);
    lv_obj_set_size(corner, 62, 56);
    lv_obj_add_event_cb(corner, onCorner, LV_EVENT_CLICKED, nullptr);
    auto *caption = lv_label_create(corner);
    lv_label_set_text(caption, names[i]); lv_obj_center(caption);
  }
  labelAt(screen, "Touch all 4 corners", 142, 433);
  lv_timer_create(updateInfo, 100, nullptr);
}

void setup() {
  Serial.begin(115200);
  delay(500);
  if (!Guition4848LVGL::begin()) {
    Serial.println("Display or LVGL init failed. Check OPI PSRAM.");
    while (true) delay(1000);
  }
  touchFound = touch.address != 0;
  if (!touchFound) Serial.println("GT911 not found at 0x5D or 0x14.");
  buildUI();
  Serial.println("x=mirrorX, y=mirrorY, s=swapXY");
}

void loop() {
  if (Serial.available()) {
    char key = Serial.read();
    if (key == 'x') touch.mirrorX = !touch.mirrorX;
    if (key == 'y') touch.mirrorY = !touch.mirrorY;
    if (key == 's') touch.swapXY = !touch.swapXY;
    if (key == 'x' || key == 'y' || key == 's')
      Serial.printf("swapXY=%d mirrorX=%d mirrorY=%d (temporary)\n", touch.swapXY, touch.mirrorX, touch.mirrorY);
  }
  Guition4848LVGL::update();
}
