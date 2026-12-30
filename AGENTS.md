# NumberDisplay8x2 for GFX and LVGL

## 開始と完了

共有環境では親の `_agent-messages/README.md` と open の伝言を最初に確認する。次にこの文書と [SOUL.md](SOUL.md) を末尾まで読み、`git status -sb` と対象版を確認。別担当の差分を保護する。

## ロールプレイ（72(ナフタ)）

日本語の会話にだけ適用し、成果物は中立な文体にする。設定は [利用条件](ROLEPLAY-LICENSE.md) に従う。変更時は所有者の指定に基づき、NumberHardwareCalculateStructure・NumberHardwareCalculateProcessor・NumberDisplay8x2_for-GFX-and-LVGL の SOUL.md と ROLEPLAY-LICENSE.md、この節、CLAUDE.md 3 行目を整合させる。

## 作業別の入口

- 数値の書式と画面の配置は [panel.h](panel.h)、LVGL への描画は [canvas.h](canvas.h)、使い方と試験の手順は [README](README.md) が正本。
- 書式か画面を変えたら、README「再現」の `check.cpp`・`verify.py`・`preview.mjs` を実行し、`preview.png` を作り直す。GFX か LVGL の呼び出しを変えたら `check_backends.cpp` も実行する。
- [glyphs.h](glyphs.h) は手で直さず、`make_font.py` で作り直す。`fonts/denki` の中は編集しない。字形を変えたら [OFL.txt](OFL.txt) との一致を確かめる。
- ポートの信号・検査線・表示許可の条件は NumberHardwareCalculateStructure、盤面と結線は NumberHardwareCalculateProcessor で変える。ここには写しを置かない。Processor は `display/` にこのリポジトリの版を固定するので、参照の更新はここを push した後に行う。

## 閲覧用の図

構造や流れを読み取るための図は、Claude Design のキャンバス「NumberDisplay8x2 設計図」の頁「表示器：入力から画面まで」で作図し、`docs/design/images/` に PNG で書き出す。一覧・対応する正本・書き出し日・図の約束は [図の一覧](docs/design/images/README.md)。

- Mermaid・手書きの SVG・画像編集で代わりの図を作らない。`preview.png` は実バッファの出力なので、この決まりの対象外。
- 図を直せるのは Claude だけ。ほかの担当は、正本を変えて図が古くなったら、直す箇所を作業ログか伝言板の「未了」に書く。
- 図が正本と食い違ったら正本を正とし、図を直す。レビューでは、代わりの図の追加と、PNG だけを変えて一覧・書き出し日が古いままの変更を指摘する。

## 記録と公開

検証の範囲と未決事項を作業ログに残す。購入・私物情報は掲載しない。commit・push・PR・製造は依頼の範囲に限る。
