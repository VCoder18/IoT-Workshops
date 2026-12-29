# ESP32 DevKit V1 Pin Reference

This reference applies to the **ESP32 DevKit V1** board (ESP32-WROOM-32 module) used in these workshops. Pin numbers below are the numbers printed on the board.

## Analog Input Pins

### Usable with WiFi (ADC1)

| Pin | ADC channel | Notes |
| --- | --- | --- |
| 32 | ADC1_CH4 | Used in Labs 1 and 3 |
| 33 | ADC1_CH5 | Used in Lab 3 |
| 34 | ADC1_CH6 | Used in Lab 3, input only |
| 35 | ADC1_CH7 | Input only |
| 36 (VP) | ADC1_CH0 | Input only |
| 37 (VN) | ADC1_CH1 | Input only |
| 38 | ADC1_CH2 | Input only |
| 39 | ADC1_CH3 | Input only |

Notes:
- `analogRead()` returns a value from 0 to 4095 by default (12-bit resolution).
- Pins 34 to 39 are input only and cannot be used as outputs or with PWM.
- The MQTT lab uses pins 32, 33 and 34 because they are on ADC1 and still work while WiFi is enabled.

### Not usable with WiFi (ADC2)

| Pin | ADC channel | Notes |
| --- | --- | --- |
| 0 | ADC2_CH1 | Strapping pin |
| 2 | ADC2_CH2 | Strapping pin, onboard LED |
| 4 | ADC2_CH0 | Not usable for `analogRead()` while WiFi is on |
| 12 | ADC2_CH5 | Strapping pin, not usable while WiFi is on |
| 13 | ADC2_CH4 | Not usable for `analogRead()` while WiFi is on |
| 14 | ADC2_CH6 | Not usable for `analogRead()` while WiFi is on |
| 15 | ADC2_CH3 | Strapping pin, not usable while WiFi is on |
| 25 | ADC2_CH8 | Used for the RGB LED blue pin in this workshop |
| 26 | ADC2_CH9 | Not usable for `analogRead()` while WiFi is on |
| 27 | ADC2_CH7 | Not usable for `analogRead()` while WiFi is on |

Notes:
- ADC2 pins cannot be used by `analogRead()` while WiFi is enabled.
- Pins 25, 26 and 27 are still fine as PWM outputs while WiFi is on.

## PWM Output Pins

### Safe to use for PWM

| Pin | Notes |
| --- | --- |
| 4 | Safe for PWM |
| 13 | Safe for PWM |
| 16 | Safe for PWM |
| 17 | Safe for PWM |
| 18 | Safe for PWM |
| 19 | Safe for PWM |
| 21 | Safe for PWM |
| 22 | Used for the RGB LED red pin in this workshop |
| 23 | Used for the RGB LED green pin in this workshop |
| 25 | Used for the RGB LED blue pin in this workshop |
| 26 | Safe for PWM |
| 27 | Safe for PWM |
| 32 | Safe for PWM |
| 33 | Safe for PWM |

### Usable for PWM with boot cautions

| Pin | Notes |
| --- | --- |
| 2 | Strapping pin, onboard LED |
| 5 | Strapping pin |
| 12 | Strapping pin, avoid pulling HIGH at boot |
| 14 | Outputs a PWM signal at boot on some boards |
| 15 | Strapping pin |

### Not usable or not recommended for PWM

| Pin | Notes |
| --- | --- |
| 0 | Strapping pin, selects boot mode |
| 1, 3 | Serial TX/RX pins |
| 6 to 11 | Connected to the SPI flash |
| 34 to 39 | Input only, no output |

Notes:
- `analogWrite(pin, value)` takes a value from 0 (off) to 255 (full brightness) and generates a PWM signal on the pin.
- Any output-capable pin can be used for PWM, but strapping pins can affect boot if external components pull them HIGH or LOW.
- The RGB LED in this workshop uses pins 22, 23 and 25, so those pins must not be used for analog inputs while the LED is connected.
