#ifndef CONFIG_H
#define CONFIG_H

// Network & MQTT
#define WIFI_SSID       "YOUR_WIFI_SSID"
#define WIFI_PASSWORD   "YOUR_WIFI_PASSWORD"
#define MQTT_BROKER     "broker.hivemq.com"
#define MQTT_PORT       1883
#define MQTT_TOPIC      "airguard/telemetry"

// Node Metadata
#define NODE_ID         "AIRGUARD-01"
#define LOCATION_NAME   "Lab-Block-A"

// Pin Definitions
#define DHT_PIN         4
#define DHT_TYPE        DHT22
#define MQ135_PIN       34     // VOC / NH3 / NOx / Smoke ADC
#define MQ7_CO_PIN      35     // Carbon Monoxide ADC
#define DUST_LED_PIN    25     // Optical dust sensor LED (if using analog GP2Y1010)
#define DUST_AO_PIN     32     // Optical dust sensor analog out
#define RELAY_FAN_PIN   26     // Exhaust / purifier relay control
#define BUZZER_PIN      14     // Audible alert
#define LED_GOOD        27     // Green indicator
#define LED_BAD         33     // Red indicator

// Thresholds
#define PM25_MOD_UGM3   35.0f
#define PM25_POOR_UGM3  75.0f
#define PM25_HAZ_UGM3   150.0f
#define MQ135_WARN_ADC  1800
#define MQ135_CRIT_ADC  2800

// Edge AI Anomaly Weights (updated by ai_engine/export_weights.py)
const float W_PM25  = 2.10f;
const float W_MQ135 = 1.65f;
const float W_CO    = 1.40f;
const float W_TEMP  = 0.55f;
const float BIAS    = -2.25f;

#endif // CONFIG_H
