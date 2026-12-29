# Workshop 3: Analog Signals & MQTT

> **Note:** The simulator does not support receiving MQTT messages, so the MQTT lab will not work in the simulator. On real hardware it will work.

## Objectives

- What is an analog signal ?
- How to read an analog value with `analogRead()`
- How to control an RGB LED with PWM using `analogWrite()`
- How to connect an ESP32 to an MQTT broker
- How to publish and subscribe to MQTT messages
- How to control an RGB LED with Potentiometers remotely through MQTT
- How to convert a 12-bit value to an 8-bit PWM value with `map()`

## Lab 1: Reading a Potentiometer

**Code:** [potentiometer.ino](potentiometer.ino)

**Explanation:**
A potentiometer is a variable resistor. Turning the knob changes the voltage on its middle pin between 0V and 3.3V. The sketch reads that voltage on GPIO32 with `analogRead(POT_PIN)` and prints the result to the Serial Monitor every 100 ms. Unlike a button, which only gives 0 or 1, an analog input gives a range of values between 0 and 4095.

**Schematic:**

![Potentiometer Circuit](./circuits/potentiometer.png)

Notes:
- The ESP32 has a 12-bit analog to digital converter, so `analogRead()` returns a value from 0 (0V) to 4095 (about 3.3V), although you can modify the resolution of the ADC between 9 and 12 bits.
- Analog input pins on the ESP32 are GPIO32 to GPIO39. GPIO34 to GPIO39 are input only; this circuit uses GPIO32, which can also be used as an output if needed.
- Open the Serial Plotter in the Arduino IDE to see the potentiometer value as a graph while you turn the knob.

## Lab 2: RGB LED Color Sequence

**Code:** [rgb_led.ino](rgb_led.ino)

**Explanation:**
An RGB LED is three LEDs (red, green and blue) in one package. By turning each color on with a different brightness we can mix new colors. The sketch uses a `setColor(r, g, b)` function that writes PWM values from 0 to 255 to the red, green and blue pins with `analogWrite()`. In `loop()`, it calls `setColor()` for red, orange, yellow, green, cyan, blue, violet, purple, gray and white in sequence, waiting 1 second between colors.

**Schematic:**

![RGB LED Circuit](./circuits/rgb_led.png)

Notes:
- The wiring in the circuit is for a common cathode RGB LED. If your LED is common anode, connect the common pin to 3V3 and invert the values (0 turns the color on at full brightness, 255 turns it off).
- `analogWrite(pin, value)` uses PWM, where 0 is off and 255 is full brightness.
- Mixing colors works like light: red + green = yellow, green + blue = cyan, red + blue = magenta, and all three together = white.
- Each PWM value from 0 to 255 is one byte, so it can be written as two hex digits. For example, red `(255, 0, 0)` is `#FF0000`, orange `(255, 127, 0)` is `#FF7F00`, and gray `(127, 127, 127)` is `#7F7F7F`.
- Always use a resistor in series with each color pin to limit the current through the LED.

## Lab 3: MQTT RGB Control

**Emitter code:** [mqtt_emitter.ino](mqtt_emitter.ino)

**Receiver code:** [mqtt_receiver.ino](mqtt_receiver.ino)

**Explanation:**
This lab uses two ESP32 boards that talk to each other through an MQTT broker (`broker.hivemq.com` on port 1883) and a shared topic (`home/b_saidani/ledrgb`).

The emitter board reads three potentiometers on GPIO32, GPIO33 and GPIO34. Every 100 ms it builds a text message with the three values in the form `r,g,b` using `snprintf()` and publishes it to the topic with `client.publish()`. If the connection to the broker drops, `client.connect()` reconnects.

The receiver board connects to WiFi and to the same broker, sets `onMessage` as the callback with `client.setCallback()` and then subscribes to the same topic with `client.subscribe()`. Whenever a message arrives, `onMessage()` copies the payload into a buffer, reads the three numbers with `sscanf()`, maps each value from 0 to 4095 into 0 to 255 and writes it to the RGB LED with `analogWrite()`. `client.loop()` in `loop()` keeps the connection alive and delivers incoming messages.


**Schematic:**

![MQTT Circuit](./circuits/mqtt_circuit.png)

Notes:
- Both boards need an internet connection to reach the same broker, but they do not need to be on the same WiFi network. The receiver uses `Mokxi` and the emitter uses `Bytecraft`; set the `SSID` and `password` in each sketch to a WiFi network that board can connect to.
- The `topic` must be unique in the whole server or else you might be intruding someone's or the opposite, that's why it is advised you use your student email name (Bonus points if you add a more specific prefix like Bytecraft).
- Both sketches must use the same `topic`. The client IDs (`emitter_esp32_EMAIL_NAME` and `receiver_esp32_EMAIL_NAME`) must be unique because the broker disconnects a client if another client connects with the same ID.
- `client.setCallback(onMessage)` must be called before `client.subscribe(topic)` so the receiver handles messages as soon as they arrive.
- Install the `PubSubClient` library by Nick O'Leary in the Arduino IDE before compiling the MQTT sketches.
- You should use MQTT instead of HTTP in IoT because its tiny headers and publish/subscribe connections dramatically reduce bandwidth, latency, and battery drain compared to HTTP's heavy text-based request-response cycle.

## Pin Reference

Check the [ESP32 DevKit V1 Pin Reference](../ESP32-DevKit-V1-Pin-Reference.md) to be sure about which pins on the ESP32 DevKit V1 (ESP32-WROOM-32) can be used for analog reading and PWM.

## Exercises

### Exercise 1: Potentiometer-Controlled Servo

Use the potentiometer from Lab 1 to control a servo motor:

- Wire the potentiometer as in Lab 1, with the middle pin on GPIO32.
- Wire the servo signal pin to GPIO5, servo VCC to 5V or VIN, and servo GND to GND with a common ground with the ESP32.
- Include the `Servo.h` library, read the potentiometer with `analogRead()`, map the value from 0 to 4095 to 0 to 180 with `map()`, and write the angle with `servo.write()`.
- Add a short delay such as `delay(15)` after each write so the servo has time to reach the new angle.

Turning the knob should move the servo arm smoothly from 0° to 180°.

### Exercise 2: RGB Crystal Ball

Turn the RGB LED from Lab 2 into a crystal ball:

- Use the same RGB LED wiring as Lab 2 (R on GPIO22, G on GPIO23, B on GPIO25).
- Use loops to make the colors fluctuate slowly instead of jumping between fixed colors. For example, use `for` loops to fade one channel from 0 to 255 and back while the other two channels fluctuate with `random()` values between 0 and 255.
- Use small PWM steps and short delays so the light looks like a glowing, shifting ball of color.
- Try different loop patterns, such as fading red while green and blue drift randomly, then fading green while red and blue drift, then fading blue while red and green drift.

### Exercise 3: MQTT Weather Station Dashboard

Build a two-board MQTT weather station with a DHT11 and the RGB LED:

- Emitter: connect the DHT11 data pin to GPIO4, read the temperature and humidity, and publish them every 2.5 seconds to the topic `home/b_saidani/weather` in the form `temperature,humidity`, for example `24.0,55.0`. Keep `delay(2500)` at the end of `loop()` so the DHT11 has time between readings.
- Receiver: subscribe to `home/b_saidani/weather`, read the temperature and humidity, choose the weather forecast from the table below and set the RGB LED (R on GPIO22, G on GPIO23, B on GPIO25) to the matching color.
- Dashboard: take the web dashboard from Workshop 1 and show the temperature, humidity and forecast text on the page. Refresh the values when the page is opened, or auto refresh the page every few seconds.
- Check the table from top to bottom so every reading matches exactly one forecast.

| Forecast | Temperature | Humidity | RGB color | Hex |
| --- | --- | --- | --- | --- |
| Stormy | 15°C or higher | 80% or higher | (127, 0, 255) | #7F00FF |
| Rainy | 15°C or higher | 70% to 79% | (0, 0, 255) | #0000FF |
| Sunny | 15°C or higher | below 50% | (255, 255, 0) | #FFFF00 |
| Cloudy | 15°C or higher | 50% to 69% | (127, 127, 127) | #7F7F7F |
| Cold | below 15°C | any | (0, 255, 255) | #00FFFF |

Notes:
- The DHT11 measures from 0°C to 50°C (about ±2°C) and from 20% to 90% relative humidity (about ±5%), so the forecast ranges are kept simple to allow for that tolerance.
- The forecast table works for every DHT11 reading: if the temperature is below 15°C the result is Cold, otherwise humidity from 80% and above is Stormy, 70% to 79% is Rainy, below 50% is Sunny, and 50% to 69% is Cloudy.

---

**Workshop 3 - Bytecraft ESTIN**
