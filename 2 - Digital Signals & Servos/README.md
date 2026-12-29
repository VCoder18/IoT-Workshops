# Workshop 2: Digital Signals & Servos

## Objectives

- What is a signal ?
- What are digital signals ?
- How to use a push button
- How to get past the push button quirks and make it a switch
- What is `millis()` and how to use it
- Using Servo motors

---

## Lab 1: Reading a Button and make it a Switch

### Step 1 : Read the button "raw"

**Code:**

```cpp
#define BTN_PIN 4 // define the pin number for the push button

void setup() {
  pinMode(BTN_PIN, INPUT); // set the button pin as an input
  Serial.begin(9600); // initialize serial communication
}

void loop() {
  bool read = digitalRead(BTN_PIN); // read the button state
  Serial.println(read); // print the button state to the serial monitor
}
```

**Explanation:**
The push button used in this workshop is a **normally closed (active-low)** button, wired to **GND**: pressing it reads **0 (LOW)**, and when released it is read as **1 (HIGH)** once pulled up. Here it is read with `pinMode(BTN_PIN, INPUT)` and `digitalRead(BTN_PIN)`, and the value is printed to the Serial Monitor every loop. This is the simplest thing you can do with a button and it is already wrong, which is the point of this step.

**Schematic:**

![Simple Button](./circuits/simple_button.png)

**The gap:** when the button is not pressed, the pin is not connected to anything, so it floats. A floating input picks up electrical noise, so `digitalRead()` returns 0 or 1 at random. The Serial Monitor prints a constant storm of 0s and 1s even when nobody touches the button.
**PS**: In practice, any two conductors separated by an insulator form a tiny capacitor + a loose wire acts as an antenna that picks up electromagnetic interference. In an environment full of electrical noise and radio waves, an unconnected wire easily picks up around ~2V of stray voltage, just enough to sit in the undefined zone and confuse a microcontroller.

![Serial output - raw button without pull-up](./graphs/serial_raw.png)

**The fix:** we need the pin to be held at a known level when the button is open. That is what a pull-up (or pull-down) resistor does.

---

### Step 2 : Add a pull-up

**Code:**

```cpp
#define BTN_PIN 4
#define LED_PIN 5 // define the pin number for the LED

void setup() {
  pinMode(BTN_PIN, INPUT_PULLUP); // enable the internal pull-up so the pin reads HIGH when released
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  bool read = digitalRead(BTN_PIN);
  digitalWrite(LED_PIN, read); // mirror the button state on the LED
  Serial.println(read);
}
```

**Explanation:**
`pinMode(BTN_PIN, INPUT_PULLUP)` enables the ESP32's internal pull-up resistor on GPIO4, which holds the pin at HIGH (1) when the button is open. Pressing the button connects the pin to GND, so it reads LOW (0). The sketch also mirrors the reading onto a LED on GPIO5 with `digitalWrite(LED_PIN, read)`. 

**PS:** You can see below a schematic that represents how it would be to wire an external Pull-Up/Pull-Down resistor of 10 kΩ, and in that case you'd use `INPUT` instead of `INPUT_PULLUP`/`INPUT_PULLDOWN` since we already wired our own, but for the rest of the workshop we used the internal Pull-Up resistance


**Schematic: External Pull-Up resistor**

![Pull-up Button](./circuits/pull_up_button.png)

**Schematic: External Pull-Down resistor**

![Pull-Down Button](./circuits/pull_down_button.png)

**Schematic: Principle of Pull-Up and Pull-Down Resistor with a Push Button**

![Pull-up Button](./circuits/pull_up_down_explanation.png)

**The gap:** the reading is now stable, but two new issues appear:
1. The LED only lights **while the button is held**, it is a momentary button, not a switch.
2. When we try to toggle a state on the press, the mechanical contacts **bounce**: instead of one clean 1 to 0 transition, the contact chatters several times over ~20 to 50 ms. The Serial Monitor records a burst of 0/1 values at both the press and the release edge.

![Serial output - pull-up, no debounce](./graphs/serial_pullup.png)

**The fix:** we need to filter the bounce and detect a single press edge.

---

A push button gives you a *momentary* signal (on while held). A **switch** should flip a state and keep it: press once to turn ON, press again to turn OFF. Getting there is an iterative process where each attempt reveals the next gap.

### Step 3 : Try to toggle on every change

**Code:**

```cpp
#define BTN_PIN 4
#define LED_PIN 5

bool lastRead; // store the previous button reading
bool ledState; // store the current LED state

void setup() {
  pinMode(BTN_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  bool read = digitalRead(BTN_PIN);
  if (read != lastRead) { // check if the reading changed
    ledState = !ledState; // toggle the LED state
  }
  lastRead = read; // remember the current reading
  digitalWrite(LED_PIN, ledState);
  Serial.println(read);
}
```

**Explanation:**
Introduces `lastRead` and `ledState`. On every loop, if the reading differs from `lastRead`, `ledState` is flipped; `lastRead` is then updated. The LED follows `ledState`.

**The gap:** any change of the reading triggers a toggle, and a real button changes the reading many times per press:
- contact bounce (because of the internal spring) produces several 1/0 hops on press, each of which toggles the LED,
- the release (0 to 1) also toggles it again,

So one press can toggle an even or odd number of times, the LED looks random and the switch is unusable.

**The fix:** ignore anything happening shorter than a fixed time window, and only act when the signal has been stable for that long.

**Code:**

```cpp
#define BTN_PIN 4
#define LED_PIN 5

#define DEBOUNCE_DELAY 50 // time the signal must stay stable before being accepted (ms)

bool lastRead;
bool ledState;
bool stableState; // store the last accepted (debounced) button state

unsigned long now; // current time from millis()
unsigned long lastDebounce; // time of the last change in the reading

void setup() {
  pinMode(BTN_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  bool read = digitalRead(BTN_PIN);
  now = millis();

  if (read != lastRead) {
    lastDebounce = now; // reset the debounce timer
  }
  if (now - lastDebounce > DEBOUNCE_DELAY) { // wait until the signal has been stable long enough
    if (read != stableState) {
      stableState = read; // accept the new state
      ledState = !ledState;
    }
  }

  lastRead = read;
  digitalWrite(LED_PIN, ledState);
  Serial.println(read);
}
```

**Explanation:**
Whenever `read != lastRead`, `lastDebounce` is reset to `now`. Only once the reading has not changed for more than `DEBOUNCE_DELAY` (50ms) is it accepted into `stableState`, and only then does `ledState` toggle.

**The gap:** the bounce is gone (one clean event per edge) but now it toggles on **both** edges:
- `stableState` goes HIGH to LOW (press), which toggles,
- `stableState` goes LOW to HIGH (release), which toggles again.

So the LED flips on at press and flips straight back at release, behaving like a momentary button again (and it turns on at boot when the first stable HIGH is accepted). We filtered the noise, but we are still listening to the wrong edge.

**The fix:** a push-button switch should only toggle when the button is **pressed**, not when it is released.

**Code:** [final_switch.ino](final_switch.ino)

**Explanation:**
Inside the stable transition, the toggle is now guarded: `if (stableState == LOW) { ledState = !ledState; }`. With `INPUT_PULLUP`, LOW means the button is pressed. The release edge updates `stableState` back to HIGH but is otherwise ignored.

**Result:** one press = one toggle. The LED latches on the first press, off on the second, and stays that way. The bounce is filtered out by the 50 ms window.

![Serial output - pull-up + debounce, toggle on LOW only](./graphs/serial_debounced.png)

---

## Lab 3: Button-Controlled Servo

**Code:** [servo.ino](servo.ino)

**Explanation:**
Servo motors are our first actuators because of how much used they are, thanks to their simplicity, low-cost, and precision, despite their limited range (0 - 180 degrees, some extend to 360). They keep track of their angle thanks to an internal potentiometer (variable resistor) and a mini control circuit which you can pilot with PWM (Pulse Width Modulation, more on that in the next workshop).

This code extends `final_switch.ino` with the `Servo` library. The servo object is attached on `SERVO_PIN` (GPIO5) in `setup()`. Each accepted press toggles `servoState` and writes the matching angle to the servo:

```cpp
if (stableState == LOW) {
    servo.write(servoState ? 90 : 0);
    servoState = !servoState;
}
```

So one press moves the servo from 0° to 90° (or back).

**Schematic:**

![Switch + Servo](./circuits/switch_servo.png)

Notes:
- Power the servo from 5V, not from a GPIO, and always share GND with the ESP32.

---

## Exercises

### Exercise 1: Traffic-Light Button Counter

Attach 3 LEDs (*Red*, *Yellow*, *Green*) and a push button. Use the debounced switch from Lab 2 (`DEBOUNCE_DELAY = 50`, toggle on press only):

- Start with **Red** ON
- From **Red**: click **once**, **Yellow** turns ON (Red stays ON)
- From **Yellow**: click **twice**, **Green** turns ON (all 3 LEDs ON)
- From **Green**: click **three times**, turn all the LEDs OFF and then turn only **Red** ON
- When all 3 LEDs are ON and you go from Green to Red, they all turn OFF and only Red is ON

The click count resets each time the state changes, so the required clicks depend on which LED is currently on.

### Exercise 2: Dual Servo - Selector + Hold-to-Sweep

Attach **2 buttons** and **2 servos**:

- **Button 1** switches which servo is active (toggles the selection between servo 1 and servo 2).
- **Button 2** is a **hold** button: while you hold it, the active servo advances forward step by step and stops at the maximum angle (180°).
- If the active servo is already at max when you press and hold Button 2 again (a **new** press, not a continuation of the previous hold), it reverses direction and sweeps back toward the minimum, stopping at the minimum.
- At the opposite end the same rule applies: a new press reverses the direction again.

Both buttons must be debounced, and only the active servo moves.

### Exercise 3: Dashboard Servo Control with Override Button

Taking the Web Dashboard approach from Workshop 1, build a page that controls the servo:

- A **range input** (slider) on the page sets the servo angle (0 to 180°). Send the angle to the ESP32 (e.g. a route like `/set?angle=...`) so the servo follows the slider.
- Add a **push button** wired to the ESP32 that **overrides** the slider and works like a switch:
  - state **0**: servo forced to **0°**
  - state **1**: servo forced to **90°**
- While the override is active the slider no longer controls the servo; turning the override off gives control back to the slider.

---

**Workshop 2 - Bytecraft ESTIN**
