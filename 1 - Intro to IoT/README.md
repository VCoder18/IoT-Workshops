# Workshop 1: Intro to IoT

## Objectives

- Quick Introduction to IoT and ESP32 Devkit microcontroller
- How to wire a LED
- How and Why use Resistors
- How to write an ESP32 Program in C
- How to make a LED blink
- How to display informations on the console
- How to read a DHT22 Temperature & Humidity Sensor
- How to use a Breadboard
- How to initialize a WiFi connection
- How to setup a Web Server

## Lab 1: Blink a LED

**Code:** [blink.ino](blink.ino)

**Explanation:**
This sketch blinks the LED connected to GPIO2 of the ESP32. In `setup()`, GPIO2 is configured as an output. In `loop()`, the LED is turned ON (`HIGH`), waits 1 second, turned OFF (`LOW`), waits 1 second, and repeats forever. This demonstrates the basic structure of an Arduino/ESP32 program (`setup` runs once, `loop` runs continuously) and digital output control.

**Schematic:**

![Lab 1 Circuit](./circuits/lab1.png)
```
ESP32 DevKit v1
   GPIO2 ──[ 220Ω ]──►|── GND
                          LED
                            (anode → resistor, cathode → GND)
```

Notes:
- GPIO2 is also the built-in LED on most ESP32 devkits, so the LED may blink even without external wiring. On Arduino it is the case for the D13 pin.
- You may use a 220Ω-330Ω resistor in series to limit current through the LED (~10-15 mA) in case of using an Arduino with 5V (20mA), but it is optional with the ESP32 DevKit which delivers only 3.3V (12mA-20mA), although in real application it is an act of safety to double-check.

## Lab 2: Temperature/Humidity Sensor + LED Alert

**Code:** [dht22.ino](dht22.ino)

**Explanation:**
Reads temperature and humidity from a DHT22 sensor on GPIO4, prints the values to the Serial Monitor (9600 baud), and turns the LED on GPIO2 ON when temperature ≥ 30 °C or humidity ≥ 80 % (alert condition), otherwise OFF. Demonstrates sensor reading, serial output, and conditional actuator control.

**Schematic:**
![Lab 2 Circuit](./circuits/lab2.png)

```
ESP32 DevKit v1                DHT22 module
   3.3V ─────────────────────── VCC
   GPIO4 ────────────────────── DATA  (+ 10 kΩ pull-up to 3.3V if bare sensor)
   GND ──────────────────────── GND

   GPIO2 ──[ 220Ω ]──►|── GND
                          LED
```

Notes:
- Some DHT22 sensor modules may have a 4th pin named NC which stands for Not-Connected which asks for it to be ignored
- We could have not used the <DHT.h> library if we wanted to and instead use analogRead() + a few equations (that you don't need to memorize by the way) to get the right quantity but for the sake of unrushed learning, we gave it a pass for now.
## Lab 3: DHT22 + LED Alert Web Dashboard

**Code:** [http_server.ino](http_server.ino)

**Explanation:**
Extends Lab 2 by connecting the ESP32 to WiFi and running a web server on port 80. Visiting the ESP32's IP address in a browser shows a page with the latest temperature, humidity, and alert status (ON/OFF). The LED still reflects the alert condition. Demonstrates WiFi connectivity, HTTP server handling, and serving dynamic HTML.

**Schematic:** Same hardware as Lab 2 (DHT22 on GPIO4 + alert LED on GPIO2). On a Breadboard. The ESP32 must be within WiFi range.
![Lab 3 Circuit](./circuits/lab3.png)

Notes:
- You will notice the Dashboard doesn't update without refresh and that is totally normal because the server listens for a request and gives a response to it, nothing more, and refreshing is the act of emitting that request again.
- You might be asking yourself why we need WiFi if the ESP32 is already connected by cable to the computer ? Well, put simply: that would be because WebServer creates an HTTP Server which relies on the corresponding network protocol, which also relies being accessible through a network with its own IP Address, and a USB cable doesn't make a network (although Ethernet would but there's no such port on the ESP32 we are using), so the solution is WiFi (either an existing one or the ESP32's)

## Exercises

### Exercise 1: Signalisation Lights

Using 3 LEDs (*Red*, *Yellow*, *Green*), build a signalisation lights system:

- Turn **ON** Red for **5s**, then turn it **OFF**
- Turn **ON** Yellow for **2s**, then turn it **OFF**
- Turn **ON** Green for **4s**, then turn it **OFF**

### Exercise 2: DHT22 Range Alerts

Using 3 LEDs (*Red*, *Yellow*, *Green*), build an alert system (only **ONE** LED ON at a time):

- **Green** if Temperature is between **18°C – 24°C** and Humidity is between **40% – 60%**
- **Yellow** if Temperature is between **15°C – 28°C** and Humidity is between **30% – 70%**
- **Red** otherwise

### Exercise 3: Upgraded Web Dashboard

Taking back the previous Web Dashboard Lab code, improve it by adding:

- Auto-refresh the Dashboard every **3s**
- Add some **Inline CSS**
- **BONUS:** Implement the DHT22 Range Alerts system by displaying the state of each LED based on the intervals above, when listening to the route ```/advanced```.

---

**Workshop 1 - 28/11/2026 - 10:15AM-11:45AM**
