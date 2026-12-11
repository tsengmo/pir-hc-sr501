#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include <SPI.h>

#define TFT_CS   5
#define TFT_RST  4
#define TFT_DC   2

Adafruit_ST7735 tft = Adafruit_ST7735(TFT_CS, TFT_DC, TFT_RST);

const int PIR_PIN = 27;
const int BUZZER_PIN = 26;
const unsigned long WARMUP_MS = 30000;      // 暖機 30 秒
const unsigned long NO_MOTION_MS = 3000;   // 測試用：30 秒無移動即警報

unsigned long startTime = 0;
unsigned long lastMotionTime = 0;
int lastShownSec = -1;
bool lastAlertState = false;

void drawStatus(const char* title, uint16_t bgColor, int idleSec) {
  tft.fillScreen(bgColor);
  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(2);
  tft.setCursor(8, 16);
  tft.println("T12 PIR");

  tft.setCursor(8, 52);
  tft.println(title);

  tft.setTextSize(1);
  tft.setCursor(8, 95);
  tft.print("Idle: ");
  tft.print(idleSec);
  tft.println(" s");
}

void setup() {
  Serial.begin(115200);
  pinMode(PIR_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  tft.initR(INITR_BLACKTAB); // 若顏色或邊緣異常，可改 INITR_GREENTAB 或 INITR_REDTAB
  tft.setRotation(1);          // 橫向顯示（160x128）

  startTime = millis();
  lastMotionTime = startTime;
  drawStatus("WARMING", ST77XX_BLUE, 0);
}

void loop() {
  unsigned long now = millis();

  // 1. 暖機階段
  if (now - startTime < WARMUP_MS) {
    int remainSec = (WARMUP_MS - (now - startTime)) / 1000;
    if (remainSec != lastShownSec) {
      lastShownSec = remainSec;
      drawStatus("WARMING", ST77XX_BLUE, remainSec);
    }
    lastMotionTime = now;
    delay(100);
    return;
  }

  // 2. 偵測移動
  if (digitalRead(PIR_PIN) == HIGH) {
    lastMotionTime = now;
    digitalWrite(BUZZER_PIN, LOW);
  }

  unsigned long elapsedMs = now - lastMotionTime;
  int elapsedSec = elapsedMs / 1000;
  bool isAlert = (elapsedMs >= NO_MOTION_MS);

  if (isAlert) {
    digitalWrite(BUZZER_PIN, (now % 1000) < 300 ? HIGH : LOW);
  } else {
    digitalWrite(BUZZER_PIN, LOW);
  }

  // 每秒或狀態切換時更新畫面，避免閃爍
  if (elapsedSec != lastShownSec || isAlert != lastAlertState) {
    lastShownSec = elapsedSec;
    lastAlertState = isAlert;
    if (isAlert) {
      drawStatus("ALERT!", ST77XX_RED, elapsedSec);
    } else {
      drawStatus("ACTIVE", ST77XX_GREEN, elapsedSec);
    }
  }

  delay(50);
}
