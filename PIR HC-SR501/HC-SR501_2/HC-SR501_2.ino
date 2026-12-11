const int PIR_PIN = 27;
const int BUZZER_PIN = 26;
const unsigned long NO_MOTION_LIMIT = 3000; // 測試用：30秒無移動即警報

unsigned long lastMotionTime = 0;
bool alerted = false;

void setup() {
  Serial.begin(115200);
  pinMode(PIR_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);
  lastMotionTime = millis();
  Serial.println("啟動中，請等約30秒暖機...");
}

void loop() {
  unsigned long now = millis();

  if (digitalRead(PIR_PIN) == HIGH) {
    lastMotionTime = now;
    digitalWrite(BUZZER_PIN, LOW);
    if (alerted) {
      Serial.println("[恢復] 偵測到活動，警報解除");
      alerted = false;
    }
  } else if (now - lastMotionTime >= NO_MOTION_LIMIT) {
    if (!alerted) {
      Serial.println("[警示] 長時間無活動，開始聲音警報！");
      alerted = true;
    }
    // 斷續警報聲（每1秒週期：叫0.3秒、停0.7秒）
    digitalWrite(BUZZER_PIN, (now % 1000) < 300 ? HIGH : LOW);
  }

  delay(50);
}
