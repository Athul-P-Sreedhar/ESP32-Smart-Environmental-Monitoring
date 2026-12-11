#include <WiFi.h>
#include <PubSubClient.h>
#include <DHTesp.h>


#define DHT_PIN 4
#define LDR_PIN 34
#define LED_PIN 2

// ---------------- WIFI CONFIGURATION ----------------
const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASSWORD = "";

// ---------------- MQTT CONFIGURATION ----------------
const char* MQTT_SERVER = "broker.emqx.io";
const int MQTT_PORT = 1883;

const char* MQTT_TOPIC =
  "upstartinterns/task04/envmonitor/esp32capstone7f3a9c/data";

// ---------------- OBJECTS ----------------
DHTesp dhtSensor;

WiFiClient wifiClient;
PubSubClient mqttClient(wifiClient);

// ---------------- TIMERS ----------------
unsigned long lastPublish = 0;
unsigned long lastMqttAttempt = 0;
unsigned long lastWifiAttempt = 0;

const unsigned long PUBLISH_INTERVAL = 5000;
const unsigned long RECONNECT_INTERVAL = 5000;

// ---------------- SENSOR SETTINGS ----------------
const int DARK_THRESHOLD = 1800;

// ---------------- WIFI CONNECTION ----------------
void connectWiFi() {
  if (WiFi.status() == WL_CONNECTED) {
    return;
  }

  Serial.println("Connecting to WiFi...");

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD, 6);

  unsigned long startTime = millis();

  while (WiFi.status() != WL_CONNECTED &&
         millis() - startTime < 20000) {
    delay(300);
    Serial.print(".");
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWiFi connected!");
    Serial.print("IP address: ");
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

  unsigned long now = millis();

  if (now - lastMqttAttempt < RECONNECT_INTERVAL) {
    return;
  }

  lastMqttAttempt = now;

  Serial.print("Connecting to MQTT...");

  String clientId = "ESP32-EnvMonitor-";
  clientId += String((uint32_t)ESP.getEfuseMac(), HEX);

  if (mqttClient.connect(clientId.c_str())) {
    Serial.println(" connected!");
  } else {
    Serial.print(" failed, state = ");
    Serial.println(mqttClient.state());
  }
}

// ---------------- SENSOR READING ----------------
void readAndPublishData() {

  TempAndHumidity data = dhtSensor.getTempAndHumidity();

  int lightRaw = analogRead(LDR_PIN);

  int lightPercent = map(lightRaw, 0, 4095, 0, 100);
  lightPercent = constrain(lightPercent, 0, 100);

  // Automatic LED control
  bool darkCondition = (lightRaw < DARK_THRESHOLD);

  digitalWrite(LED_PIN, darkCondition ? HIGH : LOW);

  // Check sensor readings
  if (isnan(data.temperature) || isnan(data.humidity)) {
    Serial.println("DHT22 reading error!");
    return;
  }

  const char* ledStatus = darkCondition ? "ON" : "OFF";

  // Prepare JSON message
  char payload[200];

  snprintf(
    payload,
    sizeof(payload),
    "{\"temperature_c\":%.1f,"
    "\"humidity_pct\":%.1f,"
    "\"light_raw\":%d,"
    "\"light_pct\":%d,"
    "\"led\":\"%s\","
    "\"uptime_s\":%lu}",
    data.temperature,
    data.humidity,
    lightRaw,
    lightPercent,
    ledStatus,
    millis() / 1000
  );

  // Serial monitor output
  Serial.println("\n------ ENVIRONMENT DATA ------");

  Serial.print("Temperature: ");
  Serial.print(data.temperature);
  Serial.println(" C");

  Serial.print("Humidity: ");
  Serial.print(data.humidity);
  Serial.println(" %");

  Serial.print("Light raw: ");
  Serial.println(lightRaw);

  Serial.print("Light level: ");
  Serial.print(lightPercent);
  Serial.println(" %");

  Serial.print("LED status: ");
  Serial.println(ledStatus);

  // Publish MQTT data
  if (mqttClient.connected()) {

    if (mqttClient.publish(MQTT_TOPIC, payload, true)) {
      Serial.println("MQTT data published successfully!");
      Serial.println(payload);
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

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  analogReadResolution(12);

  dhtSensor.setup(DHT_PIN, DHTesp::DHT22);

  Serial.println("\n==============================");
  Serial.println("SMART ENVIRONMENT MONITOR");
  Serial.println("UPSTART INTERNS - TASK 04");
  Serial.println("==============================");

  connectWiFi();

  mqttClient.setServer(MQTT_SERVER, MQTT_PORT);
  mqttClient.setBufferSize(256);
  mqttClient.setKeepAlive(30);
  mqttClient.setSocketTimeout(5);

  Serial.println("System initialization completed.");
}

// ---------------- MAIN LOOP ----------------
void loop() {

  unsigned long now = millis();

  // Maintain WiFi connection
  if (WiFi.status() != WL_CONNECTED) {

    if (now - lastWifiAttempt >= 10000) {
      lastWifiAttempt = now;
      connectWiFi();
    }

  } else {

    // Maintain MQTT connection
    if (!mqttClient.connected()) {
      connectMQTT();
    }

    mqttClient.loop();
  }

  // Publish readings periodically
  if (now - lastPublish >= PUBLISH_INTERVAL) {

    lastPublish = now;

    if (WiFi.status() == WL_CONNECTED) {
      readAndPublishData();
    } else {
      Serial.println("Waiting for WiFi...");
    }
  }

  delay(10);
}
