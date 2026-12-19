# AirGuard – Smart Air Quality Monitoring System

A complete project build package for an IoT + AI-enabled **Smart Air Quality Monitoring System** designed for indoor spaces, campuses, industrial zones, and urban roadside stations. It measures particulate matter (`PM2.5`/`PM10` via PMS5003/GP2Y1010AU0F-style UART/analog hookup), toxic/combustible gases (`MQ-135` air quality, `MQ-7` CO), temperature & humidity (`DHT22`), computes an on-device **AQI & AI trend/anomaly score** on an ESP32, and streams JSON telemetry over MQTT to a Flask live dashboard.

## Directory Structure
```
airguard_smart_air_quality/
├── README.md
├── requirements.txt
├── firmware/
│   ├── esp32_airguard.ino
│   └── config.h
├── ai_engine/
│   ├── generate_aqi_data.py
│   ├── train_aqi_model.py
│   └── export_weights.py
├── backend/
│   ├── airguard_server.py
│   └── aqi_rules.py
├── dashboard/
│   └── index.html
└── hardware/
    ├── bill_of_materials.csv
    └── wiring_guide.txt
```

## Quick Start

### 1. Train the AI AQI Classifier & Export Edge Weights
```bash
pip install -r requirements.txt
python ai_engine/generate_aqi_data.py
python ai_engine/train_aqi_model.py
python ai_engine/export_weights.py
```

### 2. Run the Backend & Live Dashboard
```bash
python backend/airguard_server.py
```
Open `http://127.0.0.1:5000` to view station cards, AQI categories (`GOOD`, `MODERATE`, `POOR`, `HAZARDOUS`), AI anomaly scores, and ventilation alerts.

### 3. Flash the ESP32 AirGuard Node
1. Open `firmware/esp32_airguard.ino` in Arduino IDE (ESP32 board support installed).
2. Install required libraries:
   - `PubSubClient`
   - `ArduinoJson`
   - `DHT sensor library`
   - `Adafruit Unified Sensor`
3. Edit Wi-Fi credentials, MQTT broker, `NODE_ID`, and `LOCATION_NAME` in `firmware/config.h`.
4. Upload to **ESP32 Dev Module**.
