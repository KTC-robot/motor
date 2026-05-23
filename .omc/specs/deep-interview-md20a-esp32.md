# Deep Interview Spec: Cytron MD20A Motor Control via Web Serial API

## Metadata
- Interview ID: di-md20a-esp32-001
- Rounds: 6
- Final Ambiguity Score: 18%
- Type: brownfield
- Generated: 2026-05-23
- Threshold: 0.20 (20%)
- Initial Context Summarized: no
- Status: PASSED

## Clarity Breakdown
| Dimension | Score | Weight | Weighted |
|-----------|-------|--------|----------|
| Goal Clarity | 0.92 | 0.35 | 0.322 |
| Constraint Clarity | 0.80 | 0.25 | 0.200 |
| Success Criteria | 0.65 | 0.25 | 0.163 |
| Context Clarity | 0.88 | 0.15 | 0.132 |
| **Total Clarity** | | | **0.817** |
| **Ambiguity** | | | **0.183 (18%)** |

## Topology
| Component | Status | Description | Coverage |
|-----------|--------|-------------|----------|
| モータードライバーインターフェース | active | MD20AへのPWM信号・方向信号生成 (PWMピン25, DIRピン35) | PWM speed control, direction, hard brake (PWM=LOW), soft stop |
| 制御ビヘイビア | active | Web Serial API経由でブラウザからESP32を制御 | Speed slider, direction toggle (stopped時のみ), hard brake btn, soft stop btn |

## Goal
ChromeブラウザのWeb Serial API経由でUSB接続されたESP32からCytron MD20Aを制御する。ブラウザ上のスライダーで速度(0-100%)を調整し、方向切り替えは停止中のみ可能。ハードブレーキとソフトストップの両方を実装する。

## Constraints
- ハードウェア: ESP32 (upesy_wroom), Cytron MD20A
- PWMピン: 25, DIRピン: 35
- 接続: USB (Web Serial API, Chrome必須)
- フレームワーク: Arduino (PlatformIO, espressif32)
- PWM周波数: 5kHz (MD20A対応範囲内)
- ボーレート: 115200
- 速度レンジ: 0-100% (スライダー) → 0-255 (8bit PWM duty)
- ハードブレーキ: PWM=LOW (0), DIR=X (don't care) — MD20Aデータシート準拠
- ソフトストップ: PWMを段階的に0まで下げる (10%/50ms ステップ)
- 方向切り替え制約: 現在速度=0の時のみ方向変更を受け付ける

## Non-Goals
- WiFi接続は不使用
- PIDフィードバック制御は対象外
- エンコーダ読み取りは対象外
- OTA更新は対象外

## Acceptance Criteria
- [ ] スライダーを動かすとモーターの速度が連続的に変化する
- [ ] 速度0の状態でのみ方向切り替えが有効になる (速度>0の時はUIで方向ボタンがdisabled)
- [ ] ハードブレーキボタン押下でPWM=0を即座に送信しモーターが急停止する
- [ ] ソフトストップボタン押下でPWM値が段階的に0まで減少する
- [ ] Web Serial APIで接続/切断が正常に動作する (接続ボタン/状態表示)
- [ ] ESP32がシリアルコマンドを受信しPWM/DIR信号を正しく出力する
- [ ] 不明なコマンドを受信しても安全に無視する

## Serial Command Protocol
| コマンド | 形式 | 説明 |
|---------|------|------|
| 速度設定 | `S<0-100>\n` | 例: `S75\n` = 75%速度 |
| 前進 | `F\n` | 方向をFORWARD (DIR=HIGH) に設定 |
| 後退 | `R\n` | 方向をREVERSE (DIR=LOW) に設定 |
| ハードブレーキ | `B\n` | PWMを即座に0へ |
| ソフトストップ | `STOP\n` | PWMを段階的に0まで下げる |

## Technical Context
- 既存 `src/main.cpp`: デフォルトテンプレートのみ (完全に上書き可)
- PWM制御: ESP32 LEDC API (`ledcSetup`, `ledcAttachPin`, `ledcWrite`)
- Webフロントエンド: プロジェクトルートに `motor_control.html` を配置 (Chromeで直接開く)
- Web Serial API: Chrome 89以降が必要

## Assumptions Exposed & Resolved
| Assumption | Challenge | Resolution |
|------------|-----------|------------|
| WiFi経由Web UIを想定 | 「USB接続でお願いします」と回答 | Web Serial API (USB直結) に変更 |
| 単純なシリアルコマンドのみ | ブラウザUIが必要と判明 | HTML/JSフロントエンドも作成対象に |
| ブレーキはソフトのみ | ハードブレーキの追加要望 | MD20Aデータシート準拠でPWM=0を即送信 |
| コマンド形式をユーザーが指定 | おまかせ回答 | シンプルテキスト形式 (`S<n>\n`等) を採用 |

## Ontology (Key Entities)
| Entity | Type | Fields | Relationships |
|--------|------|--------|---------------|
| MotorController | core domain | pwmPin, dirPin, currentSpeed, direction, isStopped | controls Motor via MD20A |
| MD20A | external system | pwmInput, dirInput | driven by MotorController |
| Motor | external system | speed, direction | driven by MD20A |
| SerialCommand | supporting | type (S/F/R/B/STOP), value | received by MotorController |
| WebUI | supporting | speedSlider, directionToggle, brakeBtn, stopBtn, connectBtn | sends SerialCommand via WebSerial |
| WebSerial | external system | port, baudRate | connects WebUI to MotorController |

## Interview Transcript
<details>
<summary>Full Q&A (6 rounds)</summary>

### Round 0 (Topology)
**Q:** トポロジー確認 — 2コンポーネント (モータードライバーインターフェース / 制御ビヘイビア)
**A:** 正しい (2コンポーネント)

### Round 1
**Q:** モーターをどのように制御したいですか？
**A:** シリアル/USBコマンドで制御
**Ambiguity:** 59.5%

### Round 2
**Q:** シリアルコマンドの形式は？
**A:** webUIで、バーを使って動かすようにしたいです。方向転換は停止中のみ切り替えられるようにしてください。また、ハードブレーキの制御も追加してください
**Ambiguity:** 49%

### Round 3
**Q:** ESP32のWiFi接続は？
**A:** USB接続でお願いします
**Ambiguity:** (topology update)

### Round 4
**Q:** "USB + Web UI" の実現方法は？
**A:** Web Serial API (推奨)
**Ambiguity:** 38%

### Round 5
**Q:** ハードブレーキとして期待している動作は？
**A:** ソフトストップとハードブレーキ両方実装。ハードブレーキはPWMがLOW、DIRはX (Don't care)
**Ambiguity:** 27%

### Round 6
**Q:** ブラウザ→ESP32のシリアルコマンド形式は？
**A:** おまかせ (推奨形式でOK)
**Ambiguity:** 18% ✅

</details>
