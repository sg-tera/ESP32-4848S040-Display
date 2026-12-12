# ESP32-4848S040 Display

English · [日本語](README.ja.md)

Arduino library for the GUITION / JCZN ESP32-4848S040 with a 4-inch, 480 × 480 ST7701 panel. All examples share [Guition4848.h](src/Guition4848.h). GT911 touch and LVGL 8 are optional.

## Vendor demo and hardware results

**The stock `4.0_LvglWidgets.ino` sketch did not display correctly as supplied on our test unit.** It comes from `4.0inch_ESP32-4848S040.zip` on the [official GUITION / JCZN demo download site](http://pan.jczn1688.com/1). The factory firmware looked correct. After flashing the downloaded demo, colors appeared inverted and text looked blurred.

| Vendor demo | DisplayTest | LVGLTouchTest |
|:---:|:---:|:---:|
| ![Distorted colors in the vendor demo](docs/images/vendor-demo.png) | ![Correct color bars and fine lines](docs/images/display-test.png) | ![Tap counter and slider on the GT911 touch test](docs/images/lvgl-touch.png) |
| Distorted colors and blurred text | Correct output with type9 at 8 MHz | GT911 touch input working |

The photos show different sketches running on the same device. The banding in the middle photo was not visible to the naked eye. The vendor demo targets an older Arduino_GFX API. The steps below use this library’s `DisplayTest` sketch.

## Run the display test

1. Download the repository ZIP from **Code → Download ZIP**. Keep it zipped.
2. In Arduino IDE, install the exact versions below and select the board options. Recheck PSRAM after switching core versions.
3. Install the ZIP via **Sketch → Include Library → Add .ZIP Library**.
4. Open **File → Examples → Guition4848 → DisplayTest**, select the port and upload.

| Arduino IDE setting | Tested value |
|---|---|
| Boards Manager → esp32 by Espressif Systems | 2.0.17 |
| Library Manager → GFX Library for Arduino | 1.4.9 |
| Board | ESP32S3 Dev Module |
| PSRAM | OPI PSRAM |
| Flash Size | 16MB (128Mb) |

The top row should show black, white, red, green, blue, yellow, cyan and magenta from left to right. The gray steps should get lighter toward the right. Check the text and the vertical and horizontal stripes by eye. A camera can introduce moiré.

In Serial Monitor at **115200 baud**, send `i` to invert, `n` to restore normal colors or `t` to redraw. A reboot restores normal colors.

## Examples and installation

All five sketches are available under **File → Examples → Guition4848** after installation.

| Sketch | What to try | Extra dependency |
|---|---|---|
| [DisplayTest](examples/DisplayTest/DisplayTest.ino) | Check colors, grayscale, text and one-pixel lines | None |
| [HelloDisplay](examples/HelloDisplay/HelloDisplay.ino) | White text and a red rectangle | None |
| [TouchPaint](examples/TouchPaint/TouchPaint.ino) | Draw with one finger. Tap the top strip to clear. | None |
| [HelloLVGL](examples/HelloLVGL/HelloLVGL.ino) | Center a label with touch disabled | LVGL 8.3.9 |
| [LVGLTouchTest](examples/LVGLTouchTest/LVGLTouchTest.ino) | Tap the counter, drag the slider and turn four corners green | LVGL 8.3.9 |

The original display and LVGL touch tests worked on one physical board. The examples here separate the drivers into headers and use upstream LVGL. They have not been retested on hardware in this form.

### Add LVGL

Install **lvgl 8.3.9** in Library Manager. Copy [config/lv_conf.h](config/lv_conf.h) to `<sketchbook>/libraries/lv_conf.h`, alongside the `lvgl` directory. Back up any existing configuration first. Use a separate sketchbook if other projects depend on LVGL 9. The configuration selects 16-bit RGB565, no byte swap and Montserrat 20/28 for the test.

```cpp
#include <Guition4848LVGL.h>

void setup() {
  if (!Guition4848LVGL::begin()) {
    while (true) delay(1000);
  }
  auto *label = lv_label_create(lv_scr_act());
  lv_label_set_text(label, "Hello, LVGL!");
  lv_obj_center(label);
}

void loop() { Guition4848LVGL::update(); }
```

[Guition4848LVGL.h](src/Guition4848LVGL.h) initializes the panel, LVGL, a 30-line buffer and optional input. Call `begin(false)` to skip touch. Call `update()` frequently from one loop. Avoid extra calls to `lv_init()` or `lv_tick_inc()`. A missing GT911 leaves the display running. Check `Guition4848LVGL::touch().address` for zero.

[Guition4848Touch.h](src/Guition4848Touch.h) also works without LVGL. Create a `Guition4848Touch` object, call `begin()` once and `poll()` in your loop. Read `pressed`, `x`, and `y`. It polls the first contact at rotation 0 via Wire (SDA 19, SCL 45, addresses 0x5D and 0x14). In LVGLTouchTest, send `x`, `y` or `s` at 115200 baud to toggle horizontal mirroring, vertical mirroring or axis swapping until reset.

## Use the header in your own sketch

With the library installed, use this sketch to draw white text and a red rectangle on black.

```cpp
#include <Guition4848.h>

void setup() {
  Serial.begin(115200);
  if (!Guition4848::begin()) {
    Serial.println("Display init failed. Check OPI PSRAM.");
    while (true) delay(1000);
  }
  auto &screen = Guition4848::display();
  screen.setTextColor(0xFFFF);
  screen.setTextSize(3);
  screen.setCursor(20, 30);
  screen.print("Hello!");
  screen.fillRect(20, 100, 200, 80, 0xF800);
}

void loop() {
  delay(10);
}
```

Call `begin()` once in `setup()`. The optional rotation argument is 0–3. `display()` returns a reference to the same Arduino_GFX display each time, so you can also use it in `loop()` without clearing the screen. Coordinates run from (0, 0) at the top left to (479, 479) at the bottom right. Colors use RGB565.

## Why these settings?

The vendor's modified Arduino_GFX 1.2.9 and upstream releases can use the same `type1` name for different initialization commands. This header selects the board-specific `st7701_type9_init_operations` in [Arduino_GFX 1.4.9](https://github.com/moononournation/Arduino_GFX/tree/v1.4.9), explicitly disables inversion (0x20) and uses an 8 MHz pixel clock. This combination produced correct output on the tested unit. The effects of initialization and clock speed were not isolated. See [issue #465](https://github.com/moononournation/Arduino_GFX/issues/465) and [issue #684](https://github.com/moononournation/Arduino_GFX/issues/684).

| Symptom | What to check |
|---|---|
| `PSRAM: 0 bytes` | Select OPI PSRAM, rebuild and upload again. |
| `Arduino_RGB_Display does not name a type` | GFX 1.4.9 excludes this class on ESP32 core 3.x. Select core 2.0.17. |
| Missing `esp32-hal-periman.h` | Check the GFX version. Use 1.4.9 with core 2.0.17. |

## License

The original headers, examples, configuration and documentation are [MIT licensed](LICENSE). No vendor packages, third-party libraries or firmware binaries are bundled. See [dependencies and firmware redistribution](DEPENDENCIES.md).
