const int PIR_PIN = 27;
const unsigned long NO_MOTION_LIMIT = 300; // 測試用：30秒無移動即提醒（單位：毫秒）

unsigned long lastMotionTime = 0;
bool alerted = false;

void setup() {
  Serial.begin(115200);
  pinMode(PIR_PIN, INPUT);
  lastMotionTime = millis();
  Serial.println("啟動中，請等約30秒暖機...");
}

void loop() {
  int motion = digitalRead(PIR_PIN);
  unsigned long now = millis();

  if (motion == HIGH) {
    lastMotionTime = now;
    if (alerted) {
      Serial.println("[恢復] 偵測到活動");
      alerted = false;
    }
  } else if (!alerted && (now - lastMotionTime >= NO_MOTION_LIMIT)) {
    Serial.println("[警示] 長時間無活動，請關懷確認！");
    alerted = true;
  }

  delay(200);
}
