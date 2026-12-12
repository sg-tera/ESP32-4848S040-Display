# ESP32-4848S040 液晶表示用ヘッダ

[English](README.md) · 日本語

GUITION / JCZN ESP32-4848S040 の4インチ液晶（ST7701、480 × 480）用のArduinoライブラリです。全サンプルが [Guition4848.h](src/Guition4848.h) を共用します。必要に応じてGT911タッチとLVGL 8も使えます。

## メーカー配布デモと実機での表示結果

[GUITION / JCZN 公式デモコード配布サイト](http://pan.jczn1688.com/1) の `4.0inch_ESP32-4848S040.zip` に含まれる **`4.0_LvglWidgets.ino` は、今回の実機ではそのままでは正常に表示できませんでした。** 工場出荷時の画面は正常でしたが、配布デモを書き込むと色が反転したように見え、文字ににじみが出ました。

| メーカー配布デモ | DisplayTest | LVGLTouchTest |
|:---:|:---:|:---:|
| ![色が崩れた配布デモ](docs/images/vendor-demo.png) | ![正常な色帯と細線](docs/images/display-test.png) | ![タップとスライダーの動作確認](docs/images/lvgl-touch.png) |
| 色の異常と文字のにじみ | type9・8 MHzで正常表示 | GT911のタッチ操作を確認 |

同じ実機で異なるスケッチを動かした写真です。中央の写真に写る縞は肉眼では見られませんでした。配布デモは旧版のArduino_GFX向けです。以下の手順では本ライブラリの `DisplayTest` を使います。

## 表示テストを動かす

1. GitHubの **Code → Download ZIP** からZIPファイルをダウンロードします。展開は不要です。
2. Arduino IDEで次のバージョンをインストールし、ボードを設定します。コアを変更した後はPSRAMの設定を再確認してください。
3. **スケッチ → ライブラリをインクルード → .ZIP形式のライブラリをインストール** でZIPを追加します。
4. **ファイル → スケッチ例 → Guition4848 → DisplayTest** を開き、ポートを選んで書き込みます。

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

インストール後は **ファイル → スケッチ例 → Guition4848** から5つの例を開けます。

| スケッチ | 確認できること | 追加の依存関係 |
|---|---|---|
| [DisplayTest](examples/DisplayTest/DisplayTest.ino) | 色、階調、文字、1ピクセル幅の線を確認 | なし |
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

ライブラリのインストール後、新しいスケッチに次のコードを書くと、黒い背景に白い文字と赤い長方形を描けます。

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
