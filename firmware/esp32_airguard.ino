/*
 * AirGuard - Smart Air Quality Monitoring System
 * MCU: ESP32 DevKit V1
 * Sensors: DHT22 (Temp/Humidity), MQ-135 (Air Quality/VOC), MQ-7 (CO), Optical Dust Sensor
 * Actuators: Exhaust/Purifier Relay, Buzzer, Status LEDs
 */

#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include <DHT.h>
#include "config.h"

DHT dht(DHT_PIN, DHT_TYPE);
WiFiClient espClient;
PubSubClient mqttClient(espClient);

unsigned long lastPublish = 0;

void connectWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to WiFi");
  int tries = 0;
  while (WiFi.status() != WL_CONNECTED && tries < 20) {
    delay(500);
    Serial.print(".");
    tries++;
  }
  Serial.println(WiFi.status() == WL_CONNECTED ? "\nWiFi connected." : "\nOffline edge mode.");
}

void reconnectMQTT() {
  if (WiFi.status() != WL_CONNECTED) return;
  if (!mqttClient.connected()) {
    String clientId = String(NODE_ID) + "-" + String(random(0xffff), HEX);
    if (mqttClient.connect(clientId.c_str())) {
      Serial.println("MQTT connected.");
    }
  }
}

float readEstimatedPM25() {
  digitalWrite(DUST_LED_PIN, LOW); // active-low LED pulse for GP2Y1010 style modules
  delayMicroseconds(280);
  int raw = analogRead(DUST_AO_PIN);
  delayMicroseconds(40);
  digitalWrite(DUST_LED_PIN, HIGH);
  delayMicroseconds(9680);

  float voltage = (raw / 4095.0f) * 3.3f;
  float pm25 = (voltage - 0.55f) * 120.0f;
  if (pm25 < 0.0f) pm25 = 0.0f;
  return pm25;
}

float computeAnomalyScore(float pm25, int mq135, int coAdc, float tempC) {
  float nPm   = pm25 / 200.0f;
  float nAir  = mq135 / 4095.0f;
  float nCo   = coAdc / 4095.0f;
  float nTemp = tempC / 50.0f;
  float z = (W_PM25 * nPm) + (W_MQ135 * nAir) + (W_CO * nCo) + (W_TEMP * nTemp) + BIAS;
  return 1.0f / (1.0f + exp(-z));
}

void setup() {
  Serial.begin(115200);
  pinMode(DUST_LED_PIN, OUTPUT);
  digitalWrite(DUST_LED_PIN, HIGH);
  pinMode(RELAY_FAN_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_GOOD, OUTPUT);
  pinMode(LED_BAD, OUTPUT);

  dht.begin();
  connectWiFi();
  mqttClient.setServer(MQTT_BROKER, MQTT_PORT);
}

void loop() {
  if (!mqttClient.connected()) reconnectMQTT();
  mqttClient.loop();

  if (millis() - lastPublish >= 3000) {
    lastPublish = millis();

    float pm25 = readEstimatedPM25();
    int mq135Adc = analogRead(MQ135_PIN);
    int coAdc = analogRead(MQ7_CO_PIN);
    float tempC = dht.readTemperature();
    float hum = dht.readHumidity();
    if (isnan(tempC)) tempC = 0.0f;
    if (isnan(hum)) hum = 0.0f;

    float anomalyScore = computeAnomalyScore(pm25, mq135Adc, coAdc, tempC);

    const char* aqiStatus = "GOOD";
    if (pm25 >= PM25_HAZ_UGM3 || mq135Adc >= MQ135_CRIT_ADC || anomalyScore >= 0.82f) {
      aqiStatus = "HAZARDOUS";
    } else if (pm25 >= PM25_POOR_UGM3 || anomalyScore >= 0.60f) {
      aqiStatus = "POOR";
    } else if (pm25 >= PM25_MOD_UGM3 || mq135Adc >= MQ135_WARN_ADC || anomalyScore >= 0.38f) {
      aqiStatus = "MODERATE";
    }

    bool isGood = (strcmp(aqiStatus, "GOOD") == 0);
    bool isHaz  = (strcmp(aqiStatus, "HAZARDOUS") == 0);
    digitalWrite(LED_GOOD, isGood);
    digitalWrite(LED_BAD, !isGood);
    digitalWrite(RELAY_FAN_PIN, !isGood); // auto-engage ventilation/purifier
    digitalWrite(BUZZER_PIN, isHaz);

    StaticJsonDocument<320> doc;
    doc["node_id"] = NODE_ID;
    doc["location"] = LOCATION_NAME;
    doc["pm25_ugm3"] = serialized(String(pm25, 1));
    doc["mq135_adc"] = mq135Adc;
    doc["co_adc"] = coAdc;
    doc["temp_c"] = serialized(String(tempC, 1));
    doc["humidity"] = serialized(String(hum, 1));
    doc["anomaly_score"] = serialized(String(anomalyScore, 3));
    doc["fan_active"] = !isGood;
    doc["status"] = aqiStatus;

    char payload[320];
    serializeJson(doc, payload);
    Serial.println(payload);

    if (mqttClient.connected()) {
      mqttClient.publish(MQTT_TOPIC, payload);
    }
  }
}
