#define POT_PIN 32 // define the pin number for the potentiometer

void setup() {
  pinMode(POT_PIN, INPUT); // set the potentiometer pin as an input
  analogReadResolution(12); // set the ADC resolution to 12 bits (0 to 4095) but it is unnecessary since it is the default resolution for ESP32 (10 bits for Arduino UNO)
  Serial.begin(9600); // initialize serial communication
}

void loop() {
  int value = analogRead(POT_PIN); // read the potentiometer value (0 to 4095)
  Serial.println(value); // print the value to the serial monitor
  delay(100); // wait 100 ms before the next reading
}
