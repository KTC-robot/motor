<!-- Generated: 2026-07-04 | Updated: 2026-07-04 -->

# motor_driver_test

## Purpose
ESP32 (upesy_wroom) を使い、Cytron MD20A モータードライバー4基を Sign-Magnitude モードで制御する PlatformIO プロジェクト。ファームウェアがシリアル経由でテキストコマンドを受け取り、PWM デューティとDIRピンを操作する。付属の `motor_control.html` は Web Serial API を使ったブラウザ上の手動操作UI。

## Key Files
| File | Description |
|------|--------------|
| `platformio.ini` | PlatformIO設定。`env:upesy_wroom` / platform=espressif32 / framework=arduino |
| `motor_control.html` | Web Serial APIでESP32に直接シリアル接続し、M0〜M3のPWM・DIR・ソフトストップを手動操作するスタンドアロンHTML(ビルド不要、ブラウザで直接開く) |
| `.gitignore` | PlatformIOの標準的な除外設定 |

## Subdirectories
| Directory | Purpose |
|-----------|---------|
| `src/` | ファームウェア本体 `main.cpp`(see `src/AGENTS.md`) |
| `include/` | PlatformIO標準の空スキャフォールド、未使用(see `include/AGENTS.md`) |
| `lib/` | PlatformIO標準の空スキャフォールド、未使用(see `lib/AGENTS.md`) |
| `test/` | PlatformIO標準の空スキャフォールド、未使用(see `test/AGENTS.md`) |

## For AI Agents

### Working In This Directory
- ファームウェアの実体は `src/main.cpp` 一択。UIは `motor_control.html` 一択。両者はシリアルコマンドプロトコルで結合されているため、片方を変更したらもう片方のプロトコル整合性も確認すること。
- コマンドプロトコル: `M<0-3>:P<0-100>`(PWMデューティ%指定) / `M<0-3>:H` / `M<0-3>:L`(DIR切替) / `M<0-3>:STOP`(ソフトストップ)。115200 baud, `\n` 終端。
- ピン番号やLEDC周波数など定数を変更する際は `src/main.cpp` 冒頭の static const 群を見ること。
- `.pio/` はビルド成果物のディレクトリなので編集・ドキュメント化の対象外。

### Testing Requirements
- 自動テストは無し(`test/`は空スキャフォールドのまま)。実機検証は PlatformIO でビルド・書き込みし、`motor_control.html` をブラウザ(Chrome/Edge、Web Serial API対応)で開いて手動確認する。
- `pio run` でビルド確認、`pio run -t upload` で書き込み。

### Common Patterns
- 4基のモーター状態はすべて `NUM_MOTORS` 長の配列でインデックス管理(currentDuties/softStopping/lastStepMs)。新しい状態を追加する場合もこの配列パターンに従う。
- コメントは日本語で書かれている。既存のコードスタイルに合わせること。

## Dependencies

### External
- Arduino framework (espressif32 platform) — `ledcAttach`/`ledcWrite` はArduinoコア v3.0以降の新API
- ブラウザ側: Web Serial API(標準APIのみ、外部ライブラリ無し)

<!-- MANUAL: Any manually added notes below this line are preserved on regeneration -->
