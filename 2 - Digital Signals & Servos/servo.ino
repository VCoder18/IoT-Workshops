#include <Servo.h> // include the servo library

#define BTN_PIN 4
#define SERVO_PIN 5 // define the pin number for the servo signal

#define DEBOUNCE_DELAY 50

bool lastRead;
bool servoState; // selects the servo angle (0 or 90 degrees)
bool stableState;

unsigned long now;
unsigned long lastDebounce;

Servo servo; // create a servo object

void setup() {
  pinMode(BTN_PIN, INPUT_PULLUP);
  Serial.begin(9600);
  servo.attach(SERVO_PIN); // initialize the servo on its pin
}

void loop() {
  bool read = digitalRead(BTN_PIN);
  now = millis();

  if (read != lastRead) {
    lastDebounce = now;
  }
  if (now - lastDebounce > DEBOUNCE_DELAY) {
    if (read != stableState) {
      stableState = read;
      if (stableState == LOW) {
        servo.write(servoState ? 90 : 0); // move the servo to 90 or 0 degrees
        servoState = !servoState;
      }
    }
  }

  lastRead = read;
  Serial.println(read);
}
