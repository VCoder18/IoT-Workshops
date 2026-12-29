#define BTN_PIN 4
#define LED_PIN 5

#define DEBOUNCE_DELAY 50

bool lastRead;
bool ledState;
bool stableState;

unsigned long now;
unsigned long lastDebounce;

void setup() {
  pinMode(BTN_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(9600);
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
      if (stableState == LOW) { // only toggle when the button is pressed
        ledState = !ledState;
      }
    }
  }

  lastRead = read;
  digitalWrite(LED_PIN, ledState);
  Serial.println(read);
}
