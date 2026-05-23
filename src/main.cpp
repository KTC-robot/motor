#include <Arduino.h>

// ============================================================
// ESP32 — Cytron MD20A (Sign-Magnitude モード)
// GPIO25 : PWM出力  (LEDC ch0, 5 kHz, 8-bit)
// GPIO32 : デジタル出力 (HIGH / LOW)
//
// Serial protocol (115200 baud, '\n' terminated):
//   P<0-100>  — GPIO25 PWM デューティ設定
//   H         — GPIO32 HIGH
//   L         — GPIO32 LOW
//   STOP      — ソフトストップ（PWM をスムーズに 0 へ）
// ============================================================

static const int PWM_PIN  = 25;
static const int DIR_PIN  = 32;

static const int LEDC_CH   = 0;
static const int LEDC_FREQ = 5000;  // Hz
static const int LEDC_BITS = 8;     // 0-255

static const int SOFT_STEP_DUTY = 1;   // 1ステップあたりの duty 減少量
static const int SOFT_STEP_MS   = 50;  // ステップ間隔 (ms) → 約1秒で停止

static int  currentDuty   = 0;
static bool softStopping  = false;
static unsigned long lastStepMs = 0;

static String serialBuf;

// ----------------------------------------------------------

static void applyDuty(int duty) {
  currentDuty = constrain(duty, 0, 255);
  ledcWrite(LEDC_CH, currentDuty);
}

static void processCmd(const String& cmd) {
  if (cmd.length() == 0) return;

  if (cmd[0] == 'P') {
    int pct  = constrain(cmd.substring(1).toInt(), 0, 100);
    int duty = map(pct, 0, 100, 0, 255);
    softStopping = false;
    applyDuty(duty);
    Serial.printf("PWM GPIO25: %d%% (duty=%d)\n", pct, duty);

  } else if (cmd == "H") {
    digitalWrite(DIR_PIN, HIGH);
    Serial.println("GPIO32: HIGH");

  } else if (cmd == "L") {
    digitalWrite(DIR_PIN, LOW);
    Serial.println("GPIO32: LOW");

  } else if (cmd == "STOP") {
    if (currentDuty > 0) {
      softStopping = true;
      lastStepMs   = millis();
      Serial.println("STOP: soft stopping...");
    }
  }
}

// ----------------------------------------------------------

void setup() {
  Serial.begin(115200);

  pinMode(DIR_PIN, OUTPUT);
  digitalWrite(DIR_PIN, LOW);

  ledcSetup(LEDC_CH, LEDC_FREQ, LEDC_BITS);
  ledcAttachPin(PWM_PIN, LEDC_CH);
  applyDuty(0);
}

void loop() {
  // ソフトストップ ランプ処理
  if (softStopping) {
    unsigned long now = millis();
    if (now - lastStepMs >= (unsigned long)SOFT_STEP_MS) {
      lastStepMs = now;
      int next = currentDuty - SOFT_STEP_DUTY;
      if (next <= 0) {
        applyDuty(0);
        softStopping = false;
        Serial.println("STOP: done");
      } else {
        applyDuty(next);
      }
    }
  }

  // シリアル受信
  while (Serial.available()) {
    char c = (char)Serial.read();
    if (c == '\n') {
      serialBuf.trim();
      processCmd(serialBuf);
      serialBuf = "";
    } else if (c != '\r') {
      serialBuf += c;
    }
  }
}
