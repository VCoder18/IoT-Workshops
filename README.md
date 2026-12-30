# IoT Workshops - Bytecraft ESTIN

A collection of hands-on IoT workshop materials organized by **Bytecraft ESTIN**. The goal is to introduce students to the Internet of Things and inspire them to experiment with it through **practical, project-centered learning** rather than theory alone.

## What's inside

- **Workshop 1: Intro to IoT** (`1 - Intro to IoT/`): ESP32 DevKit basics, blinking an LED, reading a DHT22 temperature & humidity sensor, triggering an alert LED, and serving sensor data over a WiFi web dashboard.
- **Workshop 2: Digital Signals & Servos** (`2 - Digital Signals & Servos/`): push-button reading and pull-up resistors, contact bounce and software debouncing, turning a button into a toggle switch, servo control, and exercises.
- **Workshop 3: Analog Signals & MQTT** (`3 - Analog Signals & MQTT/`): reading analog potentiometers, RGB LED color mixing with PWM, and controlling the RGB LED remotely over MQTT.
- More workshops to follow.

Each workshop folder contains its own `README.md` with objectives, labs, schematics, and exercises.

## Tools we use

- **Mokxi simulator**: an online simulator used to build and test circuits and code without physical hardware. Great for getting started quickly.
- **Arduino IDE**: for writing and flashing ESP32 sketches.

> **Note:** The Mokxi simulator does not support receiving MQTT messages, so the MQTT lab in Workshop 3 will not work in the simulator. On real hardware it will work.

## A note on sensor readings (PS)

When reading sensors, you may get `NaN` (Not a Number) values if you read too frequently. The DHT22 needs time between readings. To avoid this, make sure to add a **`delay(2500);`** at the **end of the `loop()` function** so the sensor has enough time to settle before the next read.

## Hands-on with real hardware

While the Mokxi simulator is perfect for learning and prototyping, **some sessions will be practical laboratories using actual equipment** (real ESP32 boards, sensors, LEDs, breadboards, and wiring). These labs let you experience the physical side of IoT: wiring, debugging, and real-world sensor behavior.

## Getting started

1. Open a workshop folder and read its `README.md`.
2. Follow the labs in order, each one builds on the previous.
3. Try the exercises to extend what you learned.

---

*Organized by Bytecraft ESTIN, making IoT approachable one workshop at a time.*