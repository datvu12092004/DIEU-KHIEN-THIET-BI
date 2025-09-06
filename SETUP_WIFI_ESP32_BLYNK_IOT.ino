#include "wifiConfig.h"
#define BLYNK_TEMPLATE_ID "TMPL66KihfRBq"
#define BLYNK_TEMPLATE_NAME "DIEU KHIEN THIET BI"
#define BLYNK_AUTH_TOKEN "QwzMX_p_-9O2SzZdtax6KseZlG2uyYni"

#include <BlynkSimpleEsp32.h>

bool blynkConnect = 0;
const int led1 = 14, led2 = 27, led3 = 26, led4 = 25;

BLYNK_CONNECTED() {
  Blynk.syncVirtual(V1, V2, V3, V4);
}

BLYNK_WRITE(V1) {
  digitalWrite(led1, param.asInt());
}
BLYNK_WRITE(V2) {
  digitalWrite(led2, param.asInt());
}
BLYNK_WRITE(V3) {
  digitalWrite(led3, param.asInt());
}
BLYNK_WRITE(V4) {
  digitalWrite(led4, param.asInt());
}

void setup() {
  Serial.begin(9600);
  wifiConfig.begin();

  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(led3, OUTPUT);
  pinMode(led4, OUTPUT);

  // Chỉ config trước, connect sẽ xử lý trong loop()
  Blynk.config(BLYNK_AUTH_TOKEN, "blynk.cloud", 80);
}

void loop() {
  wifiConfig.run();

  if (WiFi.status() == WL_CONNECTED) {
    if (blynkConnect == 0) {
      Serial.println("Connecting to Blynk cloud...!");
      if (Blynk.connect(5000)) {
        Serial.println("Connected to Blynk cloud!");
        blynkConnect = 1;
      } else {
        Serial.println("Connection failed. Try again later.");
      }
    }
    if (!Blynk.connected()) blynkConnect = 0;
    Blynk.run();
  }
}
