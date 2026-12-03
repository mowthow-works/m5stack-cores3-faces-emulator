# Native SDL2 Simulator Build (`m5unified-sdl-harness`)

`M5StackNesEmu` を WSL2 (Ubuntu + WSLg) 上の `m5unified-sdl-harness` で高速ビルド・ネイティブ実行するための接続レシピです。

## 構成

- `native_sim/CMakeLists.txt`: ハーネス (`m5_sdl_shims`) と `firmware/` ソースを接続し、`m5stack_nes_emu` をビルド
- `native_sim/embed_stubs.c`: 埋め込みデータシンボル（空 `roms.bin` / `logo.png`）を提供
- `native_sim/xip_hook.cpp`: `/xip/` 仮想パスを `fmemopen` 経由でアクティブ ROM バッファに接続
- `native_sim/wifi_stub.cpp`: Wi-Fi 転送メニュー項目用スタブ（`fileTransferRun`）

## ビルド手順（WSL2）

ビルド生成物は Windows 側ではなく Linux 側（`~/build/m5stack-nes-emu-sdl`）に配置します。

```bash
cmake -S native_sim -B ~/build/m5stack-nes-emu-sdl -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build ~/build/m5stack-nes-emu-sdl --parallel
```

※ ハーネスリポジトリのパスが既定（`../../M5StackRemoteDebugger`）と異なる場合は `-DM5_HARNESS_DIR=<path>` を指定してください。

### 所要時間の実測値（WSL2）

- **初回 CMake configure（依存 `FetchContent` 含む）**: 約 34s / フルビルド: 約 17s
- **`firmware/src/menu.cpp` を 1 行変更した増分ビルド**: `real 31.63s`（`user 2.87s`, `sys 2.80s`）
  - コンパイル・リンク自体の CPU 時間は約 5.7s ですが、`/mnt/e`（9P マウント）上の `file(GLOB ... CONFIGURE_DEPENDS)` 再スキャンにより実測約 32s かかっています。

## 実行方法（ROM フォルダのマウント）

`M5_SDL_SD_ROOT` に `roms/` サブディレクトリを含むフォルダを指定すると、SD カード上の ROM 一覧が表示されます（セーブデータ・設定は `$M5_SDL_SD_ROOT/states` や `$M5_SDL_FLASH_ROOT`・`$M5_SDL_PREFS_PATH` に保存されます）。

```bash
M5_SDL_SD_ROOT=/path/to/your_sd_root \
M5_SDL_FLASH_ROOT=/tmp/nes_emu_flash \
M5_SDL_PREFS_PATH=/tmp/nes_emu_prefs.ini \
  ~/build/m5stack-nes-emu-sdl/m5stack_nes_emu
```

## 実機との挙動の違い

- **Select + Start 長押し / メニュー復帰 (`esp_restart()`)**:
  - 実機では ESP32 がソフトウェアリセットし、起動時にゲーム一覧メニューへ復帰します。
  - SDL ネイティブ環境では `esp_restart()` がプロセスのクリーン終了（`SDL_QUIT`）として実装されているため、ウィンドウが終了します。再起動したい場合はコマンドを再実行してください。
- **電源・充電モード / バッテリー表示 (`power_mode.cpp`, `battery.cpp`)**:
  - SDL 環境では PMIC（AXP2101）が存在しないため `M5.Power.getType()` が `pmic_unknown` となり、充電モード設定はスキップされます。

## キーボード割り当て（Faces Gamepad3 / I2C `0x08`）

| ボタン | PC キー |
|---|---|
| UP / DOWN / LEFT / RIGHT | `↑` `↓` `←` `→` または `W` `S` `A` `D` |
| A / B | `Z` / `X` または `J` / `K` |
| SELECT / START | `Tab` (`右 Shift`) / `Enter` (`Space`) |
