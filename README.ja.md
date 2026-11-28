# M5Stack CoreS3 + Faces 用 NES / ゲームボーイ エミュレータ

> [English README](README.md)

**M5Stack CoreS3 SE**、**Faces Bottom3** ベース、**Faces Gamepad3** パネルを組み合わせて作るポケットサイズのレトロゲーム機です。microSD カードから NES（ファミコン）やゲームボーイ／ゲームボーイカラーのゲームをプレイでき、ベース内蔵バッテリーでの駆動、画面端の色に連動する 10 個の RGB LED「アンビライト」、PC なしで変更できる本体設定機能を備えています。

![Nova the Squirrel をプレイ中の本体。左右の LED が画面の色に連動している](docs/images/hero-nes.jpg)

> **動作状況:** M5Stack CoreS3 SE の実機 1 台で動作確認済みです（無印 CoreS3 は未検証）。ゲームは microSD カードからの読み込み、またはファームウェアへの埋め込みの両方に対応しています。

<p align="center"><img src="docs/images/demo.gif" alt="Libbet and the Magic Floor（ゲームボーイ）のデモ画面" width="360"></p>

## 主な機能

- **NES（Nofrendo）:** 60 Hz エミュレーション、全フレームを画面に描画（インターレース方式：1 フレーム目で偶数ライン、次のフレームで奇数ラインを描画）、画面を 272x240 に横方向へ拡大（当時のテレビでは NES のピクセルが横長に表示されていたため）、22050 Hz サウンド出力。
- **ゲームボーイ／カラー（gnuboy）:** 59.73 Hz、5:3 比率で 266x240（縦フルサイズ）にスケーリング、約 30 fps。
- **ゲームメニュー:** FAT32 フォーマットの microSD カード内の `/roms`（最大 64 本）およびファームウェアに埋め込まれたゲームを一覧表示。最後に遊んだゲームを記憶し、セーブデータは `/nes_saves` と `/gb_saves` に保存されます。
- **ステートセーブ対応ポーズメニュー（Select + Start）:** バッテリーバックアップ非対応のゲームでも、いつでも途中セーブ・再開が可能。SD カード上のゲームのステートは SD カードへ、埋め込みゲームのステートは本体のフラッシュメモリへ保存されます。
- **Faces Bottom3 LED:** 10 個の LED が画面左右端の色に連動します（左右それぞれ幅 16 px の帯を 5 分割し、各領域の代表色を対応する LED に表示）。明るさは 5 段階で調整可能。音量調整時（右側）、画面輝度調整時（左側）、バッテリー残量低下時の赤色点滅にも使用されます。
- **バッテリー:** ベース内蔵の 600 mAh バッテリーでケーブルなし駆動が可能。残量（％）と充電状態を画面に表示し、本体側 USB-C からの充電時は 4 つの充電モード（Normal、Fast、Smart 40-80%、Off）を選択できます。
- **タッチ操作:** 画面下に印刷されたアイコンで操作可能。ゲーム中は右端ストリップの上部にバッテリーアイコン、左端に画面輝度とアンビライトのバーが表示されます（初代ゲームボーイのように、左がコントラスト、右が音量の配置）。
- **Wi-Fi ファイル転送:** 本体が独自の Wi-Fi ネットワークを立ち上げて QR コードを表示し、Web ブラウザからゲームやセーブデータを管理できます。
- 画面表示言語は英語またはブラジルポルトガル語を選択可能（ビルドオプション）。

## 本 Fork での変更点

本家（[silasgubi/m5stack-cores3-faces-emulator](https://github.com/silasgubi/m5stack-cores3-faces-emulator) v1.5.0）からの変更点は以下の通りです。

- **追加の NES マッパー対応および修正（#1）:**
  - `firmware/lib/nofrendo/src/nes/mmclist.c` に **Mapper 73**（Konami VRC3）、**Mapper 87**（16K VROM switch）、**Mapper 93**（Sunsoft-3R）を登録して有効化。
  - **Mapper 93**（`firmware/lib/nofrendo/src/mappers/map093.c`）の誤った `ppu_mirror()` 切替処理を削除し、ROM ヘッダ固定ミラーリングを使用するように修正（画面乱れを解消）。
  - **Mapper 206**（Namco 108/118 / DxROM）を `firmware/lib/nofrendo/src/mappers/map206.c` として新規実装し有効化。
- **ROM 起動失敗時のエラー画面改善（#3）:** NES / ゲームボーイの ROM 起動に失敗した際、電源 OFF しかできなかった挙動を改め、**Back to menu** 表示を追加して任意のボタン押下でゲームメニューへ戻れるように修正。
- **M5Launcher 対応（#5）:** 設定メニューに **Exit to Launcher** を追加（[M5Launcher](https://github.com/bmorcelli/Launcher) から起動時のみ自動表示、単独書き込み時は非表示）。ビルド後に M5Launcher 用バイナリを `firmware/dist/M5Stack-CoreS3-NES-GB-Emulator.bin` へ自動出力するスクリプトを追加。
- **日本語ドキュメント追加（#2）:** [README.ja.md](README.ja.md) を追加。

### 動作確認済みソフト（NES）

| タイトル | 備考 |
|---|---|
| スターフォース | 動作確認済み |
| チャレンジャー | 動作確認済み |
| スパルタンX | 動作確認済み |
| ゼビウス | 動作確認済み |
| 沙羅曼蛇 | 動作確認済み（本 Fork で Mapper 73 有効化） |
| ファンタジーゾーン | 動作確認済み（本 Fork で Mapper 93 有効化・ミラーリング修正） |
| パロディウスだ! | 動作確認済み |
| ツインビー | 動作確認済み（本 Fork で Mapper 87 有効化） |
| グラディウス | 動作確認済み |
| 森田将棋 | 動作確認済み |
| 4人打ち麻雀 | 動作確認済み |
| プロ野球ファミリースタジアム'88 | 動作確認済み（本 Fork で Mapper 206 新規実装） |
| スーパーマリオブラザーズ | 動作確認済み |
| 忍者くん 魔城の冒険 | 動作確認済み |
| スターソルジャー | 動作確認済み |
| マイティボンジャック | 動作確認済み |
| スーパーマリオブラザーズ3 | 動作確認済み |

## 必要なもの

| パーツ | 備考 |
|---|---|
| M5Stack **CoreS3 SE** | 動作確認済みの唯一のボード。 |
| M5Stack **Faces Bottom3** (SKU A168) | バッテリー付き。 |
| **Faces Gamepad3** パネル | I2C 経由で入力を読み取り。 |
| FAT32 **microSD カード** | 任意（ゲームをファームウェアに埋め込むことも可能）。 |
| USB-C データケーブル | ファームウェア書き込み用。 |

**ベースの SELECTION スイッチは「Core2/CoreS3」側に設定してください。**「Core」側にすると LED のデータラインがスピーカーのデータピンに接続されてしまい、LED が動作しません（詳細は [docs/LESSONS.md](docs/LESSONS.md) を参照）。ベース背面のスライドスイッチはバッテリーの接続を切り替えます。「I」が ON、「O」が OFF です。

<p align="center"><img src="docs/images/back.jpg" alt="バッテリースイッチがある Faces Bottom3 ベースの背面" width="360"></p>

## ビルドと書き込み

[PlatformIO](https://platformio.org/)（Python 3.10 〜 3.13）が必要です。

```sh
cd firmware
pio device list                                       # ESP32-S3 のポート確認（USB VID:PID 303A:1001）
pio run -e cores3                                     # ビルドのみ確認（英語表示）
pio run -e cores3 -t upload --upload-port <PORT>      # 書き込み（英語表示）
pio run -e cores3-ptbr -t upload --upload-port <PORT> # 書き込み（ブラジルポルトガル語表示）
```

- **組み立てたままの書き込み:** Faces Bottom3 と合体した状態では CoreS3 SE の RST ボタンが継ぎ目に隠れて物理的に押せませんが、USB-C データケーブルで接続すれば ESP32-S3 の USB-Serial/JTAG 経由の自動リセットが働くため、**組み立てたまま**書き込みできます。
- **Windows / クラウド同期フォルダの注意:** リポジトリおよび PlatformIO のビルドフォルダは OneDrive や Google Drive などのクラウド同期フォルダの外に配置してください（必要に応じて環境変数 `PLATFORMIO_WORKSPACE_DIR` を設定）。Windows で `pip install platformio` 後に `pio` に PATH が通っていない場合は、Python の `Scripts` フォルダ内（例: `%LOCALAPPDATA%\Programs\Python\Python312\Scripts\pio.exe`）から実行してください。

ゲームを 1 つも入れなくてもビルドできます。SD カードなしで遊びたい場合は、`firmware/data/roms/`（git 管理外）に `.nes`、`.gb`、または `.gbc` ファイルを配置すると、ビルド前スクリプトがファームウェアにパックします（ファイル名がメニュー表示名になります）。また、任意で `firmware/data/logo.png`（240x180）を置くと、テキストの起動画面をロゴ画像に置き換えられます。

### M5Launcher からの起動

[M5Launcher](https://github.com/bmorcelli/Launcher)（`Launcher-m5stack-cores3.bin`）を使うと、他のファームウェアと切り替えながら SD カードから本エミュレータを起動できます。

1. M5Stack CoreS3 SE に CoreS3 向け M5Launcher を書き込みます。
2. `pio run -e cores3` でビルドすると、`firmware/dist/M5Stack-CoreS3-NES-GB-Emulator.bin` が自動生成されます。
3. その `.bin` ファイルを FAT32 の microSD カードにコピーし、M5Launcher のメニューから選択してインストール・起動します。
4. エミュレータから M5Launcher へ戻りたいときは、ゲームメニューで `Select`（設定）を開き、**Exit to Launcher** を選択します。M5Launcher の起動画面が表示されたら数秒以内に画面をタッチするとメニューに入れます（放置すると自動的にエミュレータが再起動します）。なお、この項目は M5Launcher 環境で起動しているときのみ表示されます。

## ゲームの準備

**ゲーム ROM は含まれていません。**ご自身で所有しているゲーム、またはフリーの自作ゲーム（Homebrew）をご用意ください。

1. microSD カードを FAT32 でフォーマットし、ルートに `roms` フォルダを作成します。
2. `.nes`、`.gb`、または `.gbc` ファイルを **ZIP 圧縮せずに** コピーします。
3. カードを挿入して電源を入れ、ゲームを選びます。

あるいはファームウェアへ埋め込むことも可能です（「ビルドと書き込み」を参照）。埋め込みゲームは SD カード内のゲームの後に一覧表示されます。動作確認済みのフリー自作ゲーム：[Nova the Squirrel](https://github.com/NovaSquirrel/NovaTheSquirrel)、[Thwaite](https://github.com/pinobatch/thwaite-nes)（NES）、[Libbet and the Magic Floor](https://github.com/pinobatch/libbet)（ゲームボーイ、Select でデモモード）、[µCity](https://github.com/AntonioND/ucity)（ゲームボーイカラー）。

NES コアは約 40 種類のカートリッジマッパー（MMC1、MMC3、MMC5 など）に対応していますが、すべてのゲームが正常に動作するわけではありません。バッテリー RAM 付きゲームボーイ／カラーカートリッジのセーブデータは SD カードに保存されます（埋め込みゲームでもセーブには SD カードが必要です）。

<p align="center"><img src="docs/images/menu.jpg" alt="ゲームメニュー" width="360"> <img src="docs/images/boot.jpg" alt="起動画面" width="360"></p>

## 操作方法

| 場所 | 操作 | 動作 |
|---|---|---|
| ゲーム中 | 十字キー、A、B、Select、Start | ゲーム操作用ボタン。 |
| ゲーム中 | **Select + Start を約 1 秒長押し** | ポーズメニュー：Continue（再開）、Save state（ステート保存）、Load state（ステート読込）、Quit to menu（メニューへ戻る／先にカートリッジセーブを書き込み）。 |
| メニュー | 上 / 下、**A** または **Start** | ゲームを選択して起動。 |
| メニュー | **Select** | 設定画面を開く。 |
| メニュー | **B** | ヘルプ画面を開く。 |
| ゲーム中（画面下アイコン） | `<` / `>` | 選択中の調整項目を下げる / 上げる（デフォルトは音量）。 |
| ゲーム中 | `o`（中央の丸） | 調整項目を切り替え：音量 → 画面輝度（左の緑バー） → アンビライト（左の水色バー、レベル 0 = オフ）。3 秒後に音量へ戻ります。 |
| ゲーム中 | 画面を約 1 秒長押し | ミュート ON / OFF。 |
| 本体 | サイドボタン短押し | 電源 ON。 |
| 本体 | サイドボタン約 4 秒長押し | 電源 OFF。 |

設定画面（メニューで Select）：バッテリーと充電モード、画面輝度（6 段階）、アンビライト（オフ＋5 段階、LED でリアルタイムプレビュー）、音量（最初の赤い枠がミュート）、Wi-Fi ファイル転送、ヘルプ。`B` で戻ります。

<p align="center"><img src="docs/images/settings.jpg" alt="アンビライト項目を選択中の設定画面" width="300"></p>

### 充電について

- 背面スイッチが「I」のとき、ベースの電池が本体バッテリーとして機能し、本体側の USB-C から充電されます。充電モード設定はこの経路のみを制御します。
- ベース側の USB-C ポートやマグネット式 Faces Charging3 ドックからの充電はベース内蔵の充電器（ステータス端子が未接続の TP4057）を経由するため、本体側からは充電状態の確認や制御ができません。ファームウェアは電圧から充電中と推定し、約 1 〜 2 分後に「Charging (base)」と表示します。背面の 4 つのポゴピンは GND、5 V 入力、CoreS3 内部 I2C バス（SDA、SCL）で、Charging3 ドック自体はパッシブ構造（5.1 kΩ の CC 抵抗付き USB-C）です。
- 充電設定は電源管理チップに保持されます。「Off」（または一時停止状態の「Smart」）にした後は、新しいファームウェアを書き込んでも、モードを戻すまで充電しない状態が維持されます。
- バッテリー残量（％）は電圧からの推定値です（チップ内蔵の残量計はこのセルを学習していません）。

### Wi-Fi ファイル転送

<p align="center"><img src="docs/images/file-transfer.jpg" alt="QR コードが表示されたファイル転送画面" width="360"></p>

設定画面から「File transfer」を選びます。本体が `M5-Emulator-XXXX` という Wi-Fi ネットワークを毎回新しい 8 桁パスワードで立ち上げ、QR コードを表示します。Wi-Fi 接続可能なスマートフォンや PC から接続し（有線 LAN のみのデスクトップ PC からはアクセスできません）、`http://10.10.0.1` を開くと、ゲームの一覧表示・アップロード・削除、セーブデータのダウンロード・復元ができます。本体で `B` を押すと終了し、再起動してメニューに戻ります。Wi-Fi はゲームプレイ中には動作しません。

IPS パネルはバックライトを消すと何も見えなくなるため、初代ゲームボーイのような反射型表示のために画面バックライトを完全にオフにすることはできません。最小輝度は電源管理チップが設定できる最も暗い段階になっています。

## 開発から得られた知見

開発中に得られた興味深い知見は [docs/LESSONS.md](docs/LESSONS.md) にまとめています。Nofrendo フレームバッファの右端ピクセル列バグ、`M5.Speaker` へのクロック駆動オーディオ供給、Faces Bottom3 の LED ピン・並び順・電力、ベースバッテリーを CoreS3 SE バッテリーとして使う仕組み、画面下タッチ操作などについて、確度とあわせて解説しています。

## 言語 / Language / Idioma

画面表示テキストはデフォルトで英語です。`cores3-ptbr` ビルド環境（`-DUI_LANG_PT_BR=1`）を使うとブラジルポルトガル語になります。すべての文字列は `firmware/src/ui_text.h` に定義されています。

## クレジットとライセンス

ゲームボーイコアが「or later」条項なしの GPL-2.0 であるため、本プロジェクトは **GNU General Public License, version 2 only**（[LICENSE](LICENSE)）の下で配布されています。MIT ライセンス由来のファイルには MIT の著作権表示を保持しています。各コンポーネント・由来・変更点は [THIRD_PARTY.md](THIRD_PARTY.md) を参照してください。本プロジェクトは Matthew Conte 氏および Nofrendo 開発者、moononournation 氏、geo-tp 氏（Cardputer Game Station）、gnuboy 開発者および Alex Duchesne 氏（retro-go）、GOROman 氏（kexi/cluade-famicom-emu-stackchan）、M5Stack の成果物の上に構築されています。

M5Stack、Faces、CoreS3、Nintendo、NES、Game Boy は各社の商標または登録商標です。本プロジェクトはこれらの企業と提携しておらず、公式に承認されたものでもありません。

## Em português

Emulador de NES e Game Boy para o M5Stack CoreS3 SE com a base Faces Bottom3 e o painel Faces Gamepad3. Compile com
`pio run -e cores3-ptbr -t upload` para a tela em português. Ponha a chave SELECTION da base em "Core2/CoreS3". Os
jogos não vêm junto: coloque arquivos `.nes`, `.gb` ou `.gbc` (sem compactar) na pasta `roms` de um cartão microSD
FAT32, ou embuta no firmware pondo-os em `firmware/data/roms/` antes de compilar. Select + Start por cerca de 1 s abre
o menu de pausa, com salvar e carregar estado.
