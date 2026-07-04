<!-- Parent: ../AGENTS.md -->
<!-- Generated: 2026-07-04 | Updated: 2026-07-04 -->

# src

## Purpose
ESP32ファームウェア本体。Cytron MD20A モータードライバー4基をシリアルコマンドで制御する。シリアル受信・コマンド解析・PWM/DIR出力・ソフトストップの状態機械を1ファイルに実装している。

## Key Files
| File | Description |
|------|--------------|
| `main.cpp` | 全ファームウェアロジック(setup/loop、コマンドパーサ、ソフトストップ処理) |

## For AI Agents

### Working In This Directory
- ピン配置は `PWM_PINS[4] = {35, 34, 33, 25}`、`DIR_PINS[4] = {32, 33, 12, 23}`(main.cpp:17-18)。DIR_PINS[1]とPWM_PINS/DIR_PINSに重複(33)がある点に注意 — 変更時は他モーターのピンと衝突しないか確認すること。
- コマンド解析は `processCmd()` が担当。フォーマットは `M<idx>:<action>` で、action は `P<0-100>` / `H` / `L` / `STOP` の4種のみ。新しいコマンドを追加する場合はこの分岐に追加する。
- ソフトストップは `loop()` 内で `SOFT_STEP_MS`(50ms)ごとに `SOFT_STEP_DUTY`(1)ずつデューティを減らす非ブロッキング処理。`delay()`は使わず、`millis()`ベースのタイマー比較で実装されている。この非ブロッキングパターンを崩さないこと(シリアル受信ループを止めないため)。
- PWM出力は `ledcAttach`/`ledcWrite` を「ピン番号」で直接指定する新API(Arduinoコア v3.0+)。旧来の `ledcSetup`/`ledcAttachPin`(チャンネル番号指定)は使われていない — 復元しないこと。

### Testing Requirements
- ユニットテストは無し。実機検証: `pio run -t upload && pio device monitor` でシリアル出力を確認しつつ、`motor_control.html` またはシリアルターミナルからコマンド(例: `M0:P50`)を送って動作確認する。

### Common Patterns
- モーターごとの状態は全て `NUM_MOTORS` 長配列でインデックス管理(`currentDuties`, `softStopping`, `lastStepMs`)。新しい状態を追加する場合もこのパターンに従う。
- 日本語コメントで意図を記述するスタイル。

## Dependencies

### Internal
- なし(単一ファイル)

### External
- `Arduino.h` (espressif32 platform, framework=arduino)

<!-- MANUAL: -->
