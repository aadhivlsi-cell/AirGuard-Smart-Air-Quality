# AirGuard — ESP32 air quality monitoring with MQTT

**ESP32 · MQTT · Python**

Track estimated PM2.5, gas sensor readings, temperature and humidity with an ESP32 and a Python Flask dashboard.

[Project guide](https://aadhivlsi-cell.github.io/projects/airguard.html) · [Source code](firmware/esp32_airguard.ino) · [Air quality rules](backend/aqi_rules.py)

Start with the analog dust input and follow `pm25_ugm3` through the project. The estimate and synthetic training data are for experiments. Use calibrated reference instruments for real exposure decisions.

Use a private MQTT broker for your experiments. Keep real credentials and identifying telemetry out of commits.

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

## What does the air quality dashboard show?

An analog dust input supplies a particulate estimate. The ESP32 sends that estimate alongside raw MQ-135 and MQ-7 values, DHT22 readings and a fan status flag. The dashboard groups readings by station.

## Try your own version

Add a comparison chart for estimated PM2.5 and a calibrated reference reading. Fork the repository to experiment and open an issue with your findings. If this guide helped you build the project, a star helps others find it.
