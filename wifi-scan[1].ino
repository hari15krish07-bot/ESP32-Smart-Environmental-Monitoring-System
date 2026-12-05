 
#include <WiFi.h>
#include <PubSubClient.h>
#include <DHTesp.h>
#include "secrets.h"

// ---------------- PIN CONFIGURATION ----------------
#define DHT_PIN 15

// ---------------- MQTT CONFIGURATION ----------------
const char* mqtt_server = "broker.hivemq.com";
const int mqtt_port = 1883;

// Use a unique device ID for your project
const char* device_id = "esp32_environment_monitor_01";

String data_topic =
  String("capstone/environment/") + device_id + "/data";

String status_topic =
  String("capstone/environment/") + device_id + "/status";

// ---------------- OBJECTS ----------------
WiFiClient espClient;
PubSubClient mqttClient(espClient);
DHTesp dhtSensor;

// ---------------- TIMING ----------------
unsigned long previousMillis = 0;
const unsigned long publishInterval = 5000;

// ---------------- WIFI CONNECTION ----------------
void connectWiFi() {

  if (WiFi.status() == WL_CONNECTED) {
    return;
  }

  Serial.println("Connecting to WiFi...");

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  unsigned long startAttempt = millis();

  while (WiFi.status() != WL_CONNECTED &&
         millis() - startAttempt < 15000) {
    delay(500);
    Serial.print(".");
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWiFi Connected!");
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("\nWiFi connection failed.");
  }
}

// ---------------- MQTT CONNECTION ----------------
void connectMQTT() {

  if (mqttClient.connected()) {
    return;
  }

  if (WiFi.status() != WL_CONNECTED) {
    return;
  }

  Serial.println("Connecting to MQTT...");

  String willMessage = "{\"status\":\"offline\"}";

  if (mqttClient.connect(
        device_id,
        status_topic.c_str(),
        1,
        true,
        willMessage.c_str())) {

    Serial.println("MQTT Connected!");

    mqttClient.publish(
      status_topic.c_str(),
      "{\"status\":\"online\"}",
      true
    );

  } else {
    Serial.print("MQTT connection failed. State: ");
    Serial.println(mqttClient.state());
  }
}

// ---------------- SENSOR READING ----------------
void readAndPublishSensorData() {

  TempAndHumidity data = dhtSensor.getTempAndHumidity();

  if (isnan(data.temperature) || isnan(data.humidity)) {
    Serial.println("Sensor reading failed!");
    return;
  }

  // Validate sensor values
  if (data.temperature < -40 || data.temperature > 80 ||
      data.humidity < 0 || data.humidity > 100) {

    Serial.println("Invalid sensor values!");
    return;
  }

  char payload[180];

  snprintf(
    payload,
    sizeof(payload),
    "{\"device_id\":\"%s\",\"temperature\":%.2f,"
    "\"humidity\":%.2f,\"uptime\":%lu}",
    device_id,
    data.temperature,
    data.humidity,
    millis() / 1000
  );

  Serial.println("\nSensor Readings");
  Serial.print("Temperature: ");
  Serial.print(data.temperature);
  Serial.println(" C");

  Serial.print("Humidity: ");
  Serial.print(data.humidity);
  Serial.println(" %");

  Serial.print("MQTT Payload: ");
  Serial.println(payload);

  if (mqttClient.connected()) {

    bool success = mqttClient.publish(
      data_topic.c_str(),
      payload
    );

    if (success) {
      Serial.println("Data published successfully!");
    } else {
      Serial.println("MQTT publishing failed!");
    }

  } else {
    Serial.println("MQTT disconnected. Data not published.");
  }
}

// ---------------- SETUP ----------------
void setup() {

  Serial.begin(115200);

  Serial.println("\nESP32 IoT Environmental Monitoring");
  Serial.println("----------------------------------");

  dhtSensor.setup(DHT_PIN, DHTesp::DHT22);

  mqttClient.setServer(mqtt_server, mqtt_port);
  mqttClient.setBufferSize(256);

  connectWiFi();
}

// ---------------- MAIN LOOP ----------------
void loop() {

  // Maintain WiFi connection
  if (WiFi.status() != WL_CONNECTED) {
    connectWiFi();
  }

  // Maintain MQTT connection
  if (WiFi.status() == WL_CONNECTED &&
      !mqttClient.connected()) {
    connectMQTT();
  }

  // Maintain MQTT communication
  if (mqttClient.connected()) {
    mqttClient.loop();
  }

  // Publish sensor data every 5 seconds
  unsigned long currentMillis = millis();

  if (currentMillis - previousMillis >= publishInterval) {

    previousMillis = currentMillis;

    if (mqttClient.connected()) {
      readAndPublishSensorData();
    }
  }

  delay(10);
}
