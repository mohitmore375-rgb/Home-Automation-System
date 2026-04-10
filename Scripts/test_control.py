#Include a small utility script to manually test your relays without needing the sensors. 
# This shows you've thought about debugging tools.
import paho.mqtt.publish as publish

# Quick script to toggle all lights for testing
broker_address = "localhost"

print("Sending Test Signal: All Relays ON")
publish.single("home/relay1", "ON", hostname=broker_address)
publish.single("home/relay2", "ON", hostname=broker_address)
publish.single("home/relay3", "ON", hostname=broker_address)

time.sleep(2)

print("Sending Test Signal: All Relays OFF")
publish.single("home/relay1", "OFF", hostname=broker_address)
# ... add more as needed