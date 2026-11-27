---
layout: default
title: CoreS3 SE + Faces でファミコンエミュレータ - セットアップ手順
---

# CoreS3 SE + Faces でファミコンエミュレータ - セットアップ手順

M5Stack CoreS3 SE + Faces Bottom3 + Faces Gamepad Panel v3.0 で、ファミコン（NES）エミュレータを動かすための手順です。

ベースプロジェクト: [silasgubi/m5stack-cores3-faces-emulator](https://github.com/silasgubi/m5stack-cores3-faces-emulator) v1.5.0
このページは、その Fork（[mowthow-works/m5stack-cores3-faces-emulator](https://github.com/mowthow-works/m5stack-cores3-faces-emulator)）のドキュメントです。実機でハマったポイントと、動かないゲームへの対応（マッパー修正）をまとめています。

> 注意: Release にビルド済みバイナリ（.bin）は付いていません。PlatformIO で自分でビルドして書き込む必要があります。

## 1. 用意するもの

- CoreS3 SE 本体
- Faces Bottom3（バッテリー内蔵 600mAh）
- Faces Gamepad Panel v3.0
- microSD カード（FAT32 で使えるもの。公式の対応は最大 16GB）
- USB-C データケーブル（充電専用は不可）
- `.nes` 形式の ROM ファイル（zip しない）
- Windows PC（VS Code または Antigravity が動くもの）

## 2. 組み立て - ここ間違えやすい

### 2.1 CoreS3 SE の黄色い底シェルは外す

2025.5.8 以降に追加された底シェル付きの SE は、**シェル付きのままでは Faces Bottom3 に刺さりません**。

- 四隅の M2.5 ネジを付属の 2.0mm 六角レンチで外し、シェルをゆっくり持ち上げて外す。コネクタ付近で引っかかる場合は無理にこじらない
- 外したシェルとネジは、単体利用に戻すとき用に保管する
- Bottom3 への固定には Bottom3 付属の M3 ネジを使う

### 2.2 スイッチを先に合わせる

1. Bottom3 裏の SELECTION スイッチを **Core2/CoreS3** 側にする
- Core 側だと LED のデータ線がスピーカーとぶつかり、LED が光らない / 音がおかしくなる
2. Bottom3 裏のバッテリー SW を **I（オン）** にする
- O だと Bottom3 のバッテリーが CoreS3 SE のバッテリーとして認識されない

### 2.3 microSD は組み立て前に Core に入れる

CoreS3 SE の microSD スロットは **Core の下辺**（RST ボタンのすぐ横）にあります。この下辺は Bottom3 / Gamepad と合体する継ぎ目そのものなので、**組み立て後はスロットが継ぎ目の中に隠れて、物理的に出し入れできません**。

- ROM を入れた microSD は、**ドッキングする前に** Core へ差しておくこと
- 組み立て後に ROM を入れ替えたい場合は、後述の Wi-Fi ファイル転送を使う

## 3. microSD の準備

1. microSD を FAT32 でフォーマットする
- 16GB を超えるカードしかない場合、先頭に 16GB の FAT32 パーティションを切ると暫定的に使える
2. ルートに `roms` フォルダを作る（小文字）
3. `.nes` / `.gb` / `.gbc` を zip せずそのまま入れる
- ファイル名がそのままメニューの表示名になる
- メニュー表示は最大 64 本まで
4. セーブ用フォルダ（`/nes_saves`、`/gb_saves`、ステートは `/states`）は自動作成される

なお、SD の中身は通常ファイルだけなので、あとで別のカードへ移すときはルートの全フォルダを PC でコピーするだけで移行できます（ファーム本体は Core 側フラッシュにあります）。

## 4. ビルド

1. リポジトリを clone する
```
git clone https://github.com/mowthow-works/m5stack-cores3-faces-emulator.git
```
2. `firmware` フォルダを VS Code（PlatformIO IDE 拡張）や Antigravity で開く（リポジトリのルートではない）
- `platformio.ini`: platform = espressif32@6.12.0 / board = m5stack-cores3 / M5Unified ^0.2.11
- board 名が `m5stack-cores3` なのは SE でも正解。SE 用の別ボード名はない
- ビルドフォルダは OneDrive / Google Drive 等のクラウド同期フォルダに置かないこと
3. ターミナルでビルド確認
```
cd firmware
pio run -e cores3
```
- 英語表示が `cores3`、ポルトガル語が `cores3-ptbr`。通常は `cores3`
- 初回はライブラリ DL が入るので数分かかる

SD なしでも動かせます: `firmware/data/roms/` に ROM を置いてビルドすると本体フラッシュに埋め込まれます（空き約 4.5MB）。最初は SD 方式が楽です。

## 5. 書き込み

**書き込みの順番に注意**

RST ボタンは SD スロットのすぐ横、つまり Core の下辺にあります。組み立て後は継ぎ目の中に隠れて**物理的に押せません**（＝手動でダウンロードモードに入れません）。

- 理想の順番: **Core 単体で先にファームを焼く → SD を差す → 組み立てる**
- すでに組み立て済みの場合は、まず USB 経由の自動リセットで書き込めるか試す（ESP32-S3 の USB Serial/JTAG 経由で esptool がブートローダに入れる場合があります。実機では組み立てたまま書き込みできました）
- 単体で焼く場合は、本体下部の RST ボタンを長押し（約2〜3秒）して内部の緑 LED が点いたら離し、ダウンロードモードに入れる

```
cd firmware
pio run -e cores3 -t upload --upload-port COM5
```

COM5 は自分の環境に置き換えてください。ポートが自動認識される場合は `--upload-port` を外しても構いません。

## 6. 初回起動チェック

- [] 起動画面が出る（3秒表示）
- [] ゲームメニューに SD の ROM 名が出る
- [] 十字キー上下 + A / Start でゲーム起動
- [] NES が 60Hz / 音 22050Hz で鳴る
- [] Bottom3 両サイドの LED 10個が画面端の色に追随する（ambilight）
- [] Select + Start を約1秒長押しでポーズメニュー（Save state / Load state / Quit）
- [] 画面下のタッチアイコンで音量・輝度変更ができる

## 7. 操作早見表

| 場面 | 操作 | 動作 |
|---|---|---|
| ゲーム中 | 十字キー, A, B, Select, Start | 通常操作 |
| ゲーム中 | Select + Start 約1秒 | ポーズ / セーブステート |
| メニュー | 上下, A or Start | 選択・起動 |
| メニュー | Select | 設定（バッテリー, 輝度, LED, 音量, Wi-Fi転送） |
| メニュー | B | ヘルプ |
| ゲーム中 | 画面を約1秒長押し | ミュート ON/OFF |
| 本体 | 側面ボタン短押し / 約4秒長押し | 電源 ON / OFF |

## 8. Wi-Fi ファイル転送

設定 → File transfer で本体が `M5-Emulator-XXXX` という AP を立てます。QR コードが出るのでスマホ / PC で接続し `http://10.10.0.1` を開くと、ROM やセーブの追加・削除ができます（SD を抜けない組み立て後の ROM 入れ替えはこれを使う）。ゲーム中は Wi-Fi は動きません。

## 9. つまずきポイント

- **メニューに ROM が出ない**: FAT32 か、`roms` がルート直下か、拡張子が `.nes`（zip じゃないか）を確認
- **LED が光らない**: SELECTION スイッチが Core2/CoreS3 側か確認
- **音が出ない / LED だけおかしい**: 同上。LED 線とスピーカー線の競合が原因のことが多い
- **アップロードできない**: データケーブルか、ダウンロードモードに入っているか、COM ポートが合っているか
- **充電が止まったまま**: 設定の Charge mode が Off / Smart（40-80%）だと USB-C 経由の充電が止まる仕様。Normal に戻す
- **GB がカクつく**: 仕様。GB / GBC は約 30fps で、メインは NES と割り切る

## 10. 対応マッパーと、動かないゲームへの対応

対応は約40種（MMC1 / MMC3 / MMC5 含む）ですが、全部のゲームが正しく動く保証はありません。最初はマッパー0や MMC1 の軽いタイトルで動作確認してから本命を試すのがおすすめです。

### 10.1 実装ファイルがあるのに未登録だったマッパー（修正済み）

v1.5.0 の Nofrendo には、以下のマッパーの実装ファイルが同梱されているのに、登録リスト `firmware/lib/nofrendo/src/nes/mmclist.c` に載っておらず無効でした。

| タイトル | マッパー | ファイル | 修正後の動作 |
|---|---|---|---|
| ツインビー | 87 | map087.c | ○ 起動OK |
| サラマンダー | 73（Konami VRC3） | map073.c | ○ 起動OK |
| ファンタジーゾーン | 93（Sunsoft） | map093.c | △ 起動するが画面が乱れる（10.2） |

修正は `mmclist.c` への登録だけです:

```c
/* extern宣言に追加 */
extern mapintf_t map73_intf;
extern mapintf_t map87_intf;
extern mapintf_t map93_intf;

/* mappers[] 配列の NULL の前に追加 */
&map73_intf,
&map87_intf,
&map93_intf,
```

### 10.2 ファンタジーゾーンの画面乱れ（対応中）

登録で起動はするようになりましたが画面が乱れます。原因は `map093.c` の実装が、書き込み値の bit0 をミラーリング切替として処理していることだと見ています。NESdev の Mapper 093 仕様では bit0 は CHR RAM enable で、ミラーリングは固定です。ゲーム側のバンク切替のたびに画面配置まで切り替わってしまうのが乱れの理由と考えられます。

対策: `map93_write` から `ppu_mirror` の分岐を外し、PRG バンク切替だけにすること（未検証）。

### 10.3 ファミスタが動かない（対応中）

ファミスタ '90〜'92 はマッパー19（登録済み）ですが、初代 / '87 / '88 / '89 はマッパー206（Namcot 108/109 系）で、このコアには 206 の実装自体がありません。手持ちの ROM の iNES ヘッダでマッパー番号を確認するのが先決です。206 だった場合は、MMC3 の簡略版（IRQ なし）として新規実装が必要です。

---

実機: CoreS3 SE + Faces Bottom3 + Gamepad Panel v3.0 で確認（2026-11-27）。
上流プロジェクト: [silasgubi/m5stack-cores3-faces-emulator](https://github.com/silasgubi/m5stack-cores3-faces-emulator)（GPL-2.0）
