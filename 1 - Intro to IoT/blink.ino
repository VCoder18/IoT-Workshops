#define LED_PIN 2 // define the pin number for the LED

void setup() {
    pinMode(LED_PIN, OUTPUT); // set the LED pin as an output
}

void loop() {
    digitalWrite(LED_PIN, HIGH); // Turn the LED on
    delay(1000);                 // Wait for 1 second
    digitalWrite(LED_PIN, LOW);  // Turn the LED off
    delay(1000);                 // Wait for 1 second
}