#define BLYNK_TEMPLATE_ID   "BLYNK_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "BLYNK_TEMPLATE_NAME"
#define BLYNK_AUTH_TOKEN    "BLYNK_AUTH_TOKEN"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

#define WIFI_SSID     "SSID_NAME"
#define WIFI_PASSWORD "WIFI_PASSWORD"

#define VPIN_VOLTAGE  V3
#define VPIN_CURRENT  V0
#define VPIN_POWER    V1
#define VPIN_ALERT    V4

const int sensorPin = 34;
float sensitivity = 0.185;
float zeroVoltage = 1.65;
//#define LED_PIN         2
#define ALERT_THRESHOLD 10.0

unsigned long lastSend = 0;
#define SEND_INTERVAL 5000 

void setup() {
  Serial.begin(115200);
 // pinMode(LED_PIN, OUTPUT);

  Blynk.begin(BLYNK_AUTH_TOKEN, WIFI_SSID, WIFI_PASSWORD);
  Serial.println("Blynk connected!");
}

void loop() {
  Blynk.run();

  float voltage = 0;
  for (int i = 0; i < 100; i++) {
    int raw = analogRead(sensorPin);
    voltage += (raw * (3.3 / 4095.0));
    delay(2);
  }
  voltage /= 100.0;

  float current = (voltage - zeroVoltage) / sensitivity;
  if (current < 0) current *= -1;
  if (current < 0.05) current = 0;

  float power = 230.0 * current;
  bool  alert = power > ALERT_THRESHOLD;

 // digitalWrite(LED_PIN, alert ? HIGH : LOW);

  Serial.printf("Voltage: %.3fV | Current: %.3fA | Power: %.0fW\n", voltage, current, power);

  if (millis() - lastSend > SEND_INTERVAL) {
    lastSend = millis();

    Blynk.virtualWrite(VPIN_VOLTAGE, voltage);
    Blynk.virtualWrite(VPIN_CURRENT, current);
    Blynk.virtualWrite(VPIN_POWER,   power);
    Blynk.virtualWrite(VPIN_ALERT,   alert ? 1 : 0);

    Serial.println("✓ Blynk updated");
  }

  delay(200);
}