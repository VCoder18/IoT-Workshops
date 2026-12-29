#include <WiFi.h>
#include <PubSubClient.h>

#define POT1 32 // define the potentiometer pins for red, green and blue
#define POT2 33
#define POT3 34

const char* SSID = "Bytecraft"; // must match the WiFi network of the receiver
const char* password = "breadboard";

const char* mqttServer = "broker.hivemq.com";
const char* topic = "home/EMAIL_NAME/ledrgb";

WiFiClient esp32Client;
PubSubClient client(esp32Client);

void setup() {
  pinMode(POT1, INPUT);
  pinMode(POT2, INPUT);
  pinMode(POT3, INPUT);

  Serial.begin(9600);

  WiFi.begin(SSID, password);
  while (WiFi.status() != WL_CONNECTED) { Serial.println("Waiting Wifi"); delay(1000); }

  client.setServer(mqttServer, 1883);
  while (!client.connected()) {
    client.connect("emitter_esp32_EMAIL_NAME");
    Serial.println("Waiting MQTT");
    delay(1000);
  }
  Serial.println("SUCCESS");
}

void loop() {
  if (!client.connected()) client.connect("emitter_esp32_EMAIL_NAME"); // reconnect if the broker drops the connection
  client.loop();
  int pot1 = analogRead(POT1); // read the three potentiometers (0 to 4095)
  int pot2 = analogRead(POT2);
  int pot3 = analogRead(POT3);
  char payload[32];
  snprintf(payload, 32, "%d,%d,%d", pot1, pot2, pot3); // build the "r,g,b" message
  client.publish(topic, payload); // send the message to the broker
  delay(100);
}
