# ESP32-4848S040 液晶表示用ヘッダ

[English](README.md) · 日本語

GUITION / JCZN ESP32-4848S040 の4インチ液晶（ST7701、480 × 480）をArduino IDEで使うための設定です。[Guition4848.h](Guition4848_DisplayTest/Guition4848.h) をスケッチにコピーすると、Arduino_GFXで文字や図形を描けます。付属のテストはLVGLなしで色、階調、文字、1ピクセル幅の線を確認できます。タッチ入力は含みません。

## 表示テストを動かす

1. GitHubの **Code → Download ZIP** からダウンロードして展開します。
2. Arduino IDEで次のバージョンをインストールし、ボードを設定します。コアを変更した後はPSRAMの設定を再確認してください。
3. ヘッダを同じフォルダーに置いたまま [Guition4848_DisplayTest.ino](Guition4848_DisplayTest/Guition4848_DisplayTest.ino) を開き、ポートを選んで書き込みます。

| Arduino IDEの設定 | 動作確認済みの値 |
|---|---|
| ボードマネージャー → esp32 by Espressif Systems | 2.0.17 |
| ライブラリマネージャー → GFX Library for Arduino | 1.4.9 |
| ボード | ESP32S3 Dev Module |
| PSRAM | OPI PSRAM |
| Flash Size | 16MB (128Mb) |

上段は左から黒・白・赤・緑・青・黄・シアン・マゼンタの順です。グレーの帯は右へ行くほど明るくなります。文字や縦横の細線は肉眼で確認してください。撮影時にモアレが写ることがあります。

シリアルモニターを **115200 baud** に設定します。`i` で色反転、`n` で通常表示、`t` で再描画できます。再起動すると通常表示に戻ります。

## 自分のスケッチで使う

新しい `.ino` と同じフォルダーに `Guition4848.h` だけをコピーします。次の例では黒い背景に白い文字と赤い長方形を描きます。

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

`setup()` で `begin()` を1回呼びます。画面を回転するときは引数に0〜3を指定します。`display()` は毎回同じ液晶オブジェクトへの参照を返します。`loop()` でも呼び出せて、呼ぶだけで画面が消えることはありません。左上が (0, 0)、右下が (479, 479) です。色はRGB565で指定します。

## この設定を選んだ理由

メーカーが修正したArduino_GFX 1.2.9と公式配布版では、同じ `type1` という名前でも初期化命令が異なる場合があります。このヘッダでは [Arduino_GFX 1.4.9](https://github.com/moononournation/Arduino_GFX/tree/v1.4.9) の機種専用設定 `st7701_type9_init_operations` を選び、色反転を明示的に解除（0x20）し、ピクセルクロックを8MHzに設定します。この組み合わせで実機の正常表示を確認しました。初期化とクロックそれぞれの影響は個別に検証していません。関連報告は [Issue #465](https://github.com/moononournation/Arduino_GFX/issues/465) と [Issue #684](https://github.com/moononournation/Arduino_GFX/issues/684) にあります。

| 症状 | 対処方法 |
|---|---|
| `PSRAM: 0 bytes` | OPI PSRAMを選択して再コンパイルし、書き込みます。 |
| `Arduino_RGB_Display does not name a type` | GFX 1.4.9はESP32コア3系でこのクラスを無効にします。コア2.0.17を選びます。 |
| `esp32-hal-periman.h` が見つからない | コア2.0.17と組み合わせるGFXを1.4.9にします。 |

## ライセンス

このリポジトリのコードと文書には [MITライセンス](LICENSE) を適用します。別途インストールするArduino_GFXとESP32 Arduinoコアには、それぞれのライセンスが適用されます。
