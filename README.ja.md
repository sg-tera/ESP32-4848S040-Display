# ESP32-4848S040 液晶表示用ヘッダ

[English](README.md) · 日本語

GUITION / JCZN ESP32-4848S040 の4インチ液晶（ST7701、480 × 480）をArduino IDEで使うための設定です。[Guition4848.h](Guition4848_DisplayTest/Guition4848.h) をスケッチにコピーすると、Arduino_GFXで文字や図形を描けます。付属のテストはLVGLなしで色、階調、文字、1ピクセル幅の線を確認できます。別のサンプルでGT911タッチとLVGL 8も利用できます。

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

## サンプルの選び方とインストール

上の表示テストは単独で動作します。以下の例を使う場合は、リポジトリのZIPを **スケッチ → ライブラリをインクルード → .ZIP形式のライブラリをインストール** で追加してください。GFXは1.4.9を使います。**ファイル → スケッチ例 → Guition4848** または下記リンクから例を開きます。

| スケッチ | 確認できること | 追加の依存関係 |
|---|---|---|
| [HelloDisplay](examples/HelloDisplay/HelloDisplay.ino) | 白い文字と赤い長方形を表示 | なし |
| [TouchPaint](examples/TouchPaint/TouchPaint.ino) | 指で描画し、上端をタップして消去 | なし |
| [HelloLVGL](examples/HelloLVGL/HelloLVGL.ino) | タッチを使わず中央にラベルを表示 | LVGL 8.3.9 |
| [LVGLTouchTest](examples/LVGLTouchTest/LVGLTouchTest.ino) | カウントボタン、スライダー、四隅のボタンが緑になるかを確認 | LVGL 8.3.9 |

元の表示テストとLVGLタッチテストは実機1台で動作を確認しました。ドライバをヘッダに分け、公式配布のLVGLを使用する今回の構成では、実機での再確認は行っていません。

### LVGLを追加する

ライブラリマネージャーで **lvgl 8.3.9** をインストールします。[config/lv_conf.h](config/lv_conf.h) を `<スケッチブック>/libraries/lv_conf.h` にコピーします。`lvgl` フォルダーと同じ階層です。既存の設定は先にバックアップしてください。LVGL 9を使う別のプロジェクトがある場合はスケッチブックを分けると共存できます。設定は16ビットRGB565、バイト交換なし、テスト用フォントはMontserrat 20・28です。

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

[Guition4848LVGL.h](src/Guition4848LVGL.h) が液晶、LVGL、30行分の描画バッファ、タッチ入力を初期化します。表示だけなら `begin(false)` とします。同じループから定期的に `update()` を呼びます。`lv_init()` や `lv_tick_inc()` の追加呼び出しは不要です。GT911が見つからなくても表示は続きます。`Guition4848LVGL::touch().address` が0ならタッチは無効です。

[Guition4848Touch.h](src/Guition4848Touch.h) はLVGLなしでも使えます。`Guition4848Touch` のオブジェクトを作成し、最初に `begin()`、ループ中に `poll()` を呼び、`pressed`、`x`、`y` を読みます。画面回転0で最初の1点を取得します。WireのSDAは19、SCLは45、探索するアドレスは0x5Dと0x14です。LVGLTouchTestではシリアルモニター（115200 baud）で `x` は左右反転、`y` は上下反転、`s` は軸交換を切り替えます。再起動で元に戻ります。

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

独自のヘッダ、スケッチ、設定、文書は [MIT](LICENSE) です。メーカー配布物、外部ライブラリ、ビルド済みバイナリは含みません。依存先のライセンスとファームウェア再配布時の注意は [依存関係](DEPENDENCIES.md) を参照してください。
