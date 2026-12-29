#define RED 22 // define the pin numbers for the RGB LED
#define GREEN 23
#define BLUE 25

// Function to set the RGB LED color using PWM values (0 to 255)
void setColor(int r, int g, int b) {
  analogWrite(RED, r); // set the red brightness
  analogWrite(GREEN, g); // set the green brightness
  analogWrite(BLUE, b); // set the blue brightness
}

void setup() {
  pinMode(RED, OUTPUT); // set the RGB LED pins as outputs
  pinMode(GREEN, OUTPUT);
  pinMode(BLUE, OUTPUT);
}

void loop() {
  setColor(255, 0, 0); // red (#FF0000)
  delay(1000);
  setColor(255, 127, 0); // orange (#FF7F00)
  delay(1000);
  setColor(255, 255, 0); // yellow (#FFFF00)
  delay(1000);
  setColor(0, 255, 0); // green (#00FF00)
  delay(1000);
  setColor(0, 255, 255); // cyan (#00FFFF)
  delay(1000);
  setColor(0, 0, 255); // blue (#0000FF)
  delay(1000);
  setColor(127, 0, 255); // violet (#7F00FF)
  delay(1000);
  setColor(127, 0, 127); // purple (#7F007F)
  delay(1000);
  setColor(127, 127, 127); // gray (#7F7F7F)
  delay(1000);
  setColor(255, 255, 255); // white (#FFFFFF)
  delay(1000);
}
