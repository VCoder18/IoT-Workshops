#include <WiFi.h>
#include <PubSubClient.h>

#define RED 22
#define GREEN 23
#define BLUE 25

const char* SSID = "Mokxi";
const char* password = "breadboard";

const char* mqttServer = "broker.hivemq.com"; // public MQTT broker address
const char* topic = "home/EMAIL_NAME/ledrgb"; // topic to subscribe to

WiFiClient esp32Client;
PubSubClient client(esp32Client); // create the MQTT client

// Function called whenever a message arrives on the subscribed topic
void onMessage(char* topic, byte* payload, unsigned int length) {
  int r, g, b;
  char buf[32];
  memcpy(buf, payload, length);
  buf[length] = '\0';
  Serial.println(buf);
  sscanf(buf, "%d,%d,%d", &r, &g, &b); // parse the "r,g,b" payload
  r = map(r, 0, 4095, 0, 255); // convert 12-bit ADC values to 8-bit PWM values
  g = map(g, 0, 4095, 0, 255);
  b = map(b, 0, 4095, 0, 255);
  analogWrite(RED, r);
  analogWrite(GREEN, g);
  analogWrite(BLUE, b);
}

void setup() {
  pinMode(RED, OUTPUT); // set the RGB pins as outputs
  pinMode(GREEN, OUTPUT);
  pinMode(BLUE, OUTPUT);

  Serial.begin(9600);

  WiFi.begin(SSID, password);
  while (WiFi.status() != WL_CONNECTED) { Serial.println("Waiting Wifi"); delay(1000); }
  client.setServer(mqttServer, 1883); // connect to the broker on port 1883
  client.setCallback(onMessage); // set the callback before subscribing
  while (!client.connected()) {
    client.connect("receiver_esp32_EMAIL_NAME");
    Serial.println("Waiting MQTT");
    delay(1000);
  }
  Serial.println("SUCCESS");
  client.subscribe(topic); // listen for messages on the topic
}

void loop() {
  client.loop(); // keep the MQTT connection alive and receive messages
}
