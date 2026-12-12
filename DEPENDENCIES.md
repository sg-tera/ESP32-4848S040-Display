# Dependencies / 依存関係

The [MIT license](LICENSE) applies to this project's own source and documentation. The following components are installed separately. Links point to the license files at the versions used for these examples.

[MITライセンス](LICENSE) の対象は本プロジェクト独自のソースと文書です。以下の依存先は別途インストールします。リンクは使用したバージョンのライセンス文書です。

| Component / 依存先 | Use / 用途 | Upstream license / 配布元のライセンス |
|---|---|---|
| Arduino-ESP32 2.0.17 | Core, Wire, SPI / ボード環境 | [LGPL 2.1](https://github.com/espressif/arduino-esp32/blob/2.0.17/LICENSE.md) |
| GFX Library for Arduino 1.4.9 | RGB display and ST7701 type9 / 液晶制御 | [BSD 2-Clause](https://github.com/moononournation/Arduino_GFX/blob/v1.4.9/license.txt) |
| LVGL 8.3.9 | Optional GUI / GUI使用時のみ | [MIT](https://github.com/lvgl/lvgl/blob/v8.3.9/LICENCE.txt) |

## Source scope / 公開範囲

The display header refers to the type9 table by symbol. The table stays in Arduino_GFX. The touch header reads GT911 reports via Wire. It does not require TAMC_GT911. The configuration file contains project settings. No vendor sketch, vendor library, third-party font, datasheet or firmware image is included.

液晶ヘッダはArduino_GFX内のtype9初期化テーブルを名前で参照します。テーブル本体は含みません。タッチヘッダはWireでGT911の座標を読み取り、TAMC_GT911には依存しません。設定ファイルにはこのプロジェクト用の値を記載しています。メーカーのスケッチや配布ライブラリ、外部フォント、仕様書、ファームウェア本体は収録していません。

## Firmware redistribution / ファームウェアの再配布

This repository distributes source only. If you distribute a compiled image or preflashed hardware, review the actual linked components and assets, including SDK and font licenses. Preserve required notices. For LGPL-covered code, check sections 5 and 6, including the applicable source and relinking requirements. This project's MIT file alone does not cover the resulting image.

ここで配布するのはソースのみです。コンパイル済みのイメージや書き込み済み製品を配布する場合は、実際に組み込んだSDKやフォントも含め、各ライセンスと必要な表示を確認してください。LGPL対象部分は第5・6条を参照し、ソース提供や再リンクに関する条件を確認してください。生成されたイメージ全体に本プロジェクトのMITだけが適用されるわけではありません。
