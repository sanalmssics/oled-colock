#include <WiFi.h>
#include <U8g2lib.h>
#include <Wire.h>
#include "time.h"

const char* ssid = "SANAL";
const char* password = "8547931827";

const char* ntpServer = "pool.ntp.org";
const long gmtOffset_sec = 19800;
const int daylightOffset_sec = 0;

U8G2_SH1106_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);

String prevTime = "";

// Draw WiFi icon
void drawWiFi(int x, int y, bool ok) {
  if (ok) {
    u8g2.drawCircle(x, y, 2);
    u8g2.drawCircle(x, y, 5);
  } else {
    u8g2.drawLine(x-4, y-4, x+4, y+4);
  }
}

// Slide animation
void slideAnimation(String oldT, String newT) {
  for (int i = 0; i <= 64; i += 4) {
    u8g2.clearBuffer();

    u8g2.setFont(u8g2_font_logisoso38_tn);

    // Old time moving up
    u8g2.drawStr(10, 40 - i, oldT.c_str());

    // New time coming from bottom
    u8g2.drawStr(10, 104 - i, newT.c_str());

    u8g2.sendBuffer();
    delay(15);
  }
}

void setup() {
  u8g2.begin();

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) delay(500);

  configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);
}

void loop() {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo)) return;

  char timeStr[6];
  char dateStr[20];

  sprintf(timeStr, "%02d:%02d", timeinfo.tm_hour, timeinfo.tm_min);
  strftime(dateStr, sizeof(dateStr), "%A, %d %B", &timeinfo);

  String currentTime = String(timeStr);

  // Animate only when minute changes
  if (prevTime != "" && prevTime != currentTime) {
    slideAnimation(prevTime, currentTime);
  }

  prevTime = currentTime;

  u8g2.clearBuffer();

  // 🔹 Top bar
  drawWiFi(120, 10, WiFi.status() == WL_CONNECTED);

  // 🔹 Big Time (center)
  u8g2.setFont(u8g2_font_logisoso38_tn);
  int w = u8g2.getStrWidth(timeStr);
  u8g2.drawStr((128 - w)/2, 42, timeStr);

  // 🔹 Date
  u8g2.setFont(u8g2_font_6x12_tf);
  int dw = u8g2.getStrWidth(dateStr);
  u8g2.drawStr((128 - dw)/2, 62, dateStr);

  u8g2.sendBuffer();

  delay(1000);
}
