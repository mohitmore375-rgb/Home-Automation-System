#This is the main script. 
# It listens to the temperature and motion data coming from the ESP32 and decides when to turn the relays on or off automatically.
import paho.mqtt.client as mqtt
import time

# --- Configuration ---
MQTT_BROKER = "localhost"  # Since this runs on the Pi itself
MQTT_PORT = 1883
TOPIC_TEMP = "home/sensors/temp"
TOPIC_MOTION = "home/sensors/motion"
TOPIC_RELAY1 = "home/relay1"

# --- Logic Thresholds ---
TEMP_THRESHOLD = 30.0  # Turn on "Fan" (Relay 1) if temp > 30°C

def on_connect(client, userdata, flags, rc):
    print(f"Connected to broker with result code {rc}")
    client.subscribe([(TOPIC_TEMP, 0), (TOPIC_MOTION, 0)])

def on_message(client, userdata, msg):
    payload = msg.payload.decode()
    print(f"Received: {msg.topic} -> {payload}")

    # Temperature Logic (e.g., Automatic Cooling)
    if msg.topic == TOPIC_TEMP:
        temp = float(payload)
        if temp > TEMP_THRESHOLD:
            client.publish(TOPIC_RELAY1, "ON")
            print("Action: Temperature high! Turning Relay 1 ON")
        else:
            client.publish(TOPIC_RELAY1, "OFF")

    # Motion Logic (e.g., Security/Lighting)
    if msg.topic == TOPIC_MOTION:
        if payload == "DETECTED":
            client.publish("home/relay2", "ON")
            print("Action: Motion detected! Turning Relay 2 ON")

# Setup MQTT Client
client = mqtt.Client()
client.on_connect = on_connect
client.on_message = on_message

client.connect(MQTT_BROKER, MQTT_PORT, 60)
client.loop_forever()