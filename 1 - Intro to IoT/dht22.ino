#include <DHT.h>

#define DHT_PIN 4 // define the data pin number for the DHT22 sensor
#define LED_PIN 2

dht DHT(DHT_PIN, DHT22); // create a DHT object for the DHT22 sensor

void setup() {
    Serial.begin(9600); // initialize serial communication

    dht.begin(); // initialize the DHT22 sensor
    pinMode(LED_PIN, OUTPUT);
}

void loop() {
    float temp = DHT.readTemperature(); // read the temperature from the DHT22 sensor
    float hum = DHT.readHumidity(); // read the humidity from the DHT22 sensor

    // print the temperature and humidity values to the serial monitor
    Serial.print("Temperature: " + String(temp) + " °C, Humidity: " + String(hum) + " %\n");

    // check if the temperature is above 30°C or humidity is above 80%, if so, turn on the LED, otherwise turn it off
    if (temp >= 30.0 || hum >= 80.0) {
        digitalWrite(LED_PIN, HIGH);
    } else {
        digitalWrite(LED_PIN, LOW);
    }
}