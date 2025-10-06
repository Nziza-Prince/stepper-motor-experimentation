#include <ESP8266WiFi.h>
#include <PubSubClient.h>

// WiFi credentials
const char* ssid = "EdNet";      // Replace with your WiFi SSID
const char* password = "Huawei@123";  // Replace with your WiFi Password

// MQTT Broker settings
const char* mqtt_server = "157.173.101.159";
const int mqtt_port = 1883;

// Define ultrasonic sensor pins4
const int trigPin = 5;  // D1 = GPIO5
const int echoPin = 4;  // D2 = GPIO4

WiFiClient espClient;
PubSubClient client(espClient);

void setup_wifi() {
    Serial.print("Connecting to WiFi...");
    WiFi.begin(ssid, password);
    while (WiFi.status() != WL_CONNECTED) {
        delay(1000);
        Serial.print(".");
    }
    Serial.println("\nWiFi Connected!");
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());
}

void reconnect() {
    while (!client.connected()) {
        Serial.print("Connecting to MQTT...");
        if (client.connect("client1")) {
            Serial.println("Connected!");
        } else {
            Serial.print("Failed, rc=");
            Serial.print(client.state());
            Serial.println(" Retrying in 5 seconds...");
            delay(5000);
        }
    }
}

void setup() {
    Serial.begin(115200);
    setup_wifi();
    client.setServer(mqtt_server, mqtt_port);
    pinMode(trigPin, OUTPUT);
    pinMode(echoPin, INPUT);
}

void loop() {
    if (!client.connected()) {
        reconnect();
    }
    client.loop();

    // Trigger ultrasonic pulse
    digitalWrite(trigPin, LOW);
    delayMicroseconds(5);
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);

    // Measure echo time
    long duration = pulseIn(echoPin, HIGH);
    float cm = (duration / 2.0) / 29.1;
    float inches = (duration / 2.0) / 74.0;

    Serial.print("Distance: ");
    Serial.print(cm);
    Serial.print(" cm, ");
    Serial.print(inches);
    Serial.println(" inches");

    // Publish data to MQTT
    String payload = String(cm) + " cm, " + String(inches) + " inches";
    client.publish("mavericks/data_distance", payload.c_str());

    delay(1000);  // Wait before next measurement
}