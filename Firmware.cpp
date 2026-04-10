#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>

// --- Configuration ---
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";
const char* mqtt_server = "192.168.1.XX"; // IP Address of your Raspberry Pi

// --- Pin Definitions ---
#define RELAY_1 26
#define RELAY_2 27
#define RELAY_3 25
#define PIR_PIN 33
#define DHT_PIN 32
#define DHTTYPE DHT11

// --- Objects ---
WiFiClient espClient;
PubSubClient client(espClient);
DHT dht(DHT_PIN, DHTTYPE);

unsigned long lastMsg = 0;

void setup_wifi() {
  delay(10);
  Serial.println();
  Serial.print("Connecting to ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi connected");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
}

void callback(char* topic, byte* payload, unsigned int length) {
  Serial.print("Message arrived [");
  Serial.print(topic);
  Serial.print("] ");

  String message;
  for (int i = 0; i < length; i++) {
    message += (char)payload[i];
  }
  Serial.println(message);

  // Relay Control Logic
  if (String(topic) == "home/relay1") {
    digitalWrite(RELAY_1, (message == "ON") ? HIGH : LOW);
  } else if (String(topic) == "home/relay2") {
    digitalWrite(RELAY_2, (message == "ON") ? HIGH : LOW);
  } else if (String(topic) == "home/relay3") {
    digitalWrite(RELAY_3, (message == "ON") ? HIGH : LOW);
  }
}

void reconnect() {
  while (!client.connected()) {
    Serial.print("Attempting MQTT connection...");
    // Create a random client ID
    String clientId = "ESP32Client-";
    clientId += String(random(0xffff), HEX);
    
    if (client.connect(clientId.c_str())) {
      Serial.println("connected");
      // Subscribe to topics
      client.subscribe("home/relay1");
      client.subscribe("home/relay2");
      client.subscribe("home/relay3");
    } else {
      Serial.print("failed, rc=");
      Serial.print(client.state());
      Serial.println(" try again in 5 seconds");
      delay(5000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  
  pinMode(RELAY_1, OUTPUT);
  pinMode(RELAY_2, OUTPUT);
  pinMode(RELAY_3, OUTPUT);
  pinMode(PIR_PIN, INPUT);

  // Initialize relays to OFF
  digitalWrite(RELAY_1, LOW);
  digitalWrite(RELAY_2, LOW);
  digitalWrite(RELAY_3, LOW);

  setup_wifi();
  client.setServer(mqtt_server, 1883);
  client.setCallback(callback);
  dht.begin();
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();

  unsigned long now = millis();
  // Publish sensor data every 10 seconds
  if (now - lastMsg > 10000) {
    lastMsg = now;

    float t = dht.readTemperature();
    int motion = digitalRead(PIR_PIN);

    if (!isnan(t)) {
      client.publish("home/sensors/temp", String(t).c_str());
    }
    client.publish("home/sensors/motion", (motion == HIGH) ? "DETECTED" : "CLEAR");
    
    Serial.print("Temp: "); Serial.println(t);
  }
}