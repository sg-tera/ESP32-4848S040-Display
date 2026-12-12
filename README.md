# ESP32-4848S040 Display

English · [日本語](README.ja.md)

Arduino display setup for the GUITION / JCZN ESP32-4848S040 with a 4-inch, 480 × 480 ST7701 panel. Copy [Guition4848.h](Guition4848_DisplayTest/Guition4848.h) into your sketch to draw with Arduino_GFX. The included test checks colors, grayscale, text and one-pixel lines without LVGL. Touch input is outside the scope of this example.

## Run the display test

1. Download the repository ZIP from **Code → Download ZIP** and extract it.
2. In Arduino IDE, install the exact versions below and select the board options. Recheck PSRAM after switching core versions.
3. Open [Guition4848_DisplayTest.ino](Guition4848_DisplayTest/Guition4848_DisplayTest.ino) with its header in the same folder. Select the port and upload.

| Arduino IDE setting | Tested value |
|---|---|
| Boards Manager → esp32 by Espressif Systems | 2.0.17 |
| Library Manager → GFX Library for Arduino | 1.4.9 |
| Board | ESP32S3 Dev Module |
| PSRAM | OPI PSRAM |
| Flash Size | 16MB (128Mb) |

The top row should show black, white, red, green, blue, yellow, cyan and magenta from left to right. The gray steps should get lighter toward the right. Check the text and the vertical and horizontal stripes by eye. A camera can introduce moiré.

In Serial Monitor at **115200 baud**, send `i` to invert, `n` to restore normal colors or `t` to redraw. A reboot restores normal colors.

## Use the header in your own sketch

Copy only `Guition4848.h` next to your new `.ino`. This example draws white text and a red rectangle on black.

```cpp
#include "Guition4848.h"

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

[MIT](LICENSE) for the code and documentation in this repository. Arduino_GFX and the ESP32 Arduino core are installed separately and retain their own licenses.
