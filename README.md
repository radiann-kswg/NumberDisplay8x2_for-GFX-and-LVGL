# NumberDisplay8x2 for GFX and LVGL

1 byte の符号付き整数と 2 byte の浮動小数を 128×64 ドットで表示する C++11 の表示器。単体で動作し、[NumHwCP8x2](https://github.com/radiann-kswg/NumberHardwareCalculateProcessor) はこのリポジトリを `display/` に固定して利用する。

上段は型と状態、中央は十進値、下段は十六進のビット列。小数を長く表示するときだけ文字を等倍にする。表示器は計算結果を読むだけで、演算器へ値を返さない。

![左列は 8、−106 と OV、受信エラー。右列は −3.75、1729、負の最小非正規化数](preview.png)

各画面は [C++ で描いた 1 bit のバッファ](panel.h) を 3 倍にして配色したもの。単色でも OK、OV、ERR の文字で判別できる。

| 入力 | DEC | HEX |
|---|---|---|
| INT8、100＋50 の折返し | −106、OV 点灯 | 96（ポート全体は FF96） |
| FP16、1.5×(−2.5) の結果を模擬 | −3.75 | C380 |
| FP16、負のゼロ | −0 | 8000 |
| FP16、非数 | NAN | ペイロードを含む 4 桁 |
| 無効 | 消灯 | 消灯 |

## 入力と更新

![型・語・表示許可・経路のOVを受け取り、値を文字にし、128×64の画面を描いてGFXとLVGLへ渡す流れ。例は0xFF96から−106、HEX 96、OV](docs/design/images/display-flow.png)

[画面の配置と 4 つの状態](docs/design/images/screen-layout.png) ・ [INT8 と FP16 の読み方](docs/design/images/int8-binary16.png) ・ [図の一覧](docs/design/images/README.md)

```cpp
#include "panel.h"
static panel::Frame frame;
// 1 byte の試験入力
frame.draw(panel::fromByte(0x96, true, true));
// 盤面の INT8 は上位バイトも保持して検査する
frame.draw(panel::format(panel::INT8_WORD, 0xff96, true, true));
// 2 byte の試験入力。上位バイト C3、下位バイト 80
frame.draw(panel::format(panel::FP16_WORD, 0xc380, true, false));
```

`draw` は更新関数内で 1 回呼ぶ。末尾の引数は順に受信検査と整定を含む表示許可、経路 OV。型を自動判定しない。例えば `0x0001` は INT8 の 1 にも FP16 の非正規化数にもなる。受信不良は `false` を渡して毎回全面を更新する。表示を更新せずに戻ると前の数値が残る。

FP16 は IEEE 754 binary16 として復号し、有限値は最大 5 有効桁。十六進は変換前の 16 bit を保持する。`ldexp` と浮動小数対応の `snprintf("%.5G")`、小数点がピリオドの環境を使う。浮動小数の書式が無効な処理系では有効化が必要。FP16 の検査線と演算器は未実装。

### Adafruit GFX

初期化済みの 128×64 以上の表示面に `panel::showGFX(screen, frame, 1, 0);` を実行する。単色用の前景 1、背景 0 の例。カラー画面なら色値を差し替える。SSD1306 など転送が必要なドライバではその後に `screen.display();` を呼ぶ。画面用の RAM 1,024 バイトに加えてドライバ用の領域が必要。

### LVGL 9

`LV_USE_CANVAS` を有効にして [canvas.h](canvas.h) を読み込む。初期化済みの画面上で一度だけキャンバスを作る。RGB565 の 1 行は 256 バイト、バッファは標準のアラインメントを想定する。

```cpp
alignas(8) static uint8_t pixels[128 * 64 * 2];
auto* canvas = lv_canvas_create(lv_screen_active());
lv_canvas_set_buffer(canvas, pixels, 128, 64, LV_COLOR_FORMAT_RGB565);
// 更新ごとに UI スレッドから呼ぶ
panel::showLVGL(canvas, frame, lv_color_hex(0x8bffdd), lv_color_hex(0x071318));
```

## 再現

このリポジトリのルートで実行する。Ubuntu の g++、Python 3.12、Node.js 24 で確認。テストでは assert を有効にする。

```sh
g++ -std=c++11 -O2 check.cpp -o /tmp/check-panel
python3 verify.py /tmp/check-panel
/tmp/check-panel /tmp/frames.bin
node preview.mjs /tmp/frames.bin
```

INT8 全 256 値と符号拡張、FP16 全 65,536 パターンを検査する。有限値は表示した十進値から元の FP16 に戻ることも照合する。組み込み先の表示速度、実機の電源投入時の状態、瞬断時のハードウェア消灯は未検証。

[描画試験](check_backends.cpp) は Adafruit GFX 1.11.11 と LVGL 9.2.2（LV_CONF_SKIP）の両方をリンクできるホスト向け。GFXcanvas1 と LVGL の RGB565 バッファを、OV・非正規化数・ERR の順に描き替え、各 24,576 画素を確認する。ホスト試験では Arduino の Print とバス関連の依存だけを代替した。LVGL は読み出し関数で初回の比較に差が出たため、描画先の RGB565 メモリを直接比較する。

## フォントとライセンス

コードは [MIT](LICENSE)。字形は以下の別ライセンスを適用する。

[shapofont](https://github.com/shapoco/shapofont) の文字をビットマップにして埋め込む方法を参考に、GFX と LVGL の両方から読める 1 行 1 バイトの配列にした。GFXfont 専用の構造体は使わない。

[でんきチップ](https://github.com/hicchicc/x8y12pxDenkiChip/tree/a9c01147fb823e2175632585acef4b32222a0679) の TTF から 29 文字を 12 px で抽出した。通常の描画やテストには同梱の `glyphs.h` だけを使う。フォント本体は再生成するときだけ `fonts/denki` に取得する。Pillow 13.0.0 で確認。

```sh
git submodule update --init -- fonts/denki
python3 make_font.py
git diff --exit-code -- glyphs.h
```

フォントの版を更新するときは OFL.txt と字形の変化を確認し、プレビューを再生成する。サブモジュール内で編集しない。[shapofont の変換手順](https://github.com/shapoco/shapofont/tree/ee18b2795b3eb64abd36ef4b92a6ac1a0d690b44) は PNG から GFXfont・LVGL 専用データを作る場合の参考資料。ここでは TTF から両方に共通の配列を直接作るため依存に含めない。

[glyphs.h](glyphs.h) の派生字形は Copyright 2026 The x8y12pxDenkiChip Project Authors、[SIL OFL 1.1](OFL.txt)。この字形を組み込んで配布するときは著作権表示を含む OFL.txt も同梱する。

会話用の設定 SOUL.md は MIT の対象外で、[別の利用条件](ROLEPLAY-LICENSE.md) による。
