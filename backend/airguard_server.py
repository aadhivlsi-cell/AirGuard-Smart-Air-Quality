import json
import threading
import time
from flask import Flask, jsonify, send_from_directory
import paho.mqtt.client as mqtt
from aqi_rules import get_recommendations

BROKER = "broker.hivemq.com"
PORT = 1883
TOPIC = "airguard/telemetry"

app = Flask(__name__, static_folder="../dashboard")
stations = {}

def on_connect(client, userdata, flags, rc):
    print(f"MQTT connected (rc={rc}), subscribing to {TOPIC}")
    client.subscribe(TOPIC)

def on_message(client, userdata, msg):
    try:
        data = json.loads(msg.payload.decode("utf-8"))
        node_id = data.get("node_id", "UNKNOWN")
        data["recommendations"] = get_recommendations(data)
        data["last_seen"] = time.strftime("%H:%M:%S")
        stations[node_id] = data
        print(f"[{data['last_seen']}] {node_id} ({data.get('location')}) -> {data.get('status')} | PM2.5={data.get('pm25_ugm3')}")
    except Exception as e:
        print(f"Telemetry parse error: {e}")

def start_mqtt():
    client = mqtt.Client()
    client.on_connect = on_connect
    client.on_message = on_message
    client.connect(BROKER, PORT, 60)
    client.loop_forever()

@app.route("/")
def index():
    return send_from_directory("../dashboard", "index.html")

@app.route("/api/stations")
def get_stations():
    return jsonify(list(stations.values()))

if __name__ == "__main__":
    t = threading.Thread(target=start_mqtt, daemon=True)
    t.start()
    app.run(host="0.0.0.0", port=5000, debug=False)
