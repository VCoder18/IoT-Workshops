#include <DHT.h>
#include <WiFi.h>
#include <WebServer.h>

#define DHT_PIN 4
#define LED_PIN 2

DHT dht(DHT_PIN, DHT22);

WebServer server(80); // create a web server object that listens on port 80

// Global variables to store temperature and humidity values (so both loop and handleRoot can access them)
float temp;
float hum;

// Function to handle the root URL ("/") and send the HTML response
void handleRoot() {
    // Create the HTML response with temperature, humidity, and alert status
    String html = "<html><body>";
    html += "<h1>DHT22 Sensor Data</h1>";
    html += "<h3>Temperature: " + String(temp) + " °C</h3>";
    html += "<h3>Humidity: " + String(hum) + " %</h3>";
    html += "<h3>Alert Status: " + String(temp >= 30.0 || hum >= 80.0 ? "ON" : "OFF") + "</h3>";
    html += "</body></html>";

    // Send the HTML response to the client
    server.send(200, "text/html", html);
}

void setup() {
    // Connect to WiFi
    WiFi.begin("your_SSID", "your_PASSWORD");
    // Wait for the connection to establish
    while (WiFi.status() != WL_CONNECTED) {
        delay(1000);
        Serial.println("Connecting to WiFi...");
    }
    Serial.println("Connected to WiFi");

    // Set up the web server and define the route for the root URL and its handler function
    server.on("/", handleRoot);
    server.begin();

    Serial.begin(9600);
    Serial.println("DHT22 Sensor Test");

    dht.begin();
    pinMode(LED_PIN, OUTPUT);
}

void loop() {
    float temp = dht.readTemperature();
    float hum = dht.readHumidity();

    // print the temperature and humidity values to the serial monitor
    Serial.print("Temperature: " + String(temp) + " °C, Humidity: " + String(hum) + " %\n");

    // Handle incoming client requests to the web server
    server.handleClient();

    if (temp >= 30.0 || hum >= 80.0) {
        digitalWrite(LED_PIN, HIGH);
    } else {
        digitalWrite(LED_PIN, LOW);
    }
}