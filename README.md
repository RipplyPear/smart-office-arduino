# Smart Office

An Arduino-based **Smart Office** prototype built as my high-school informatics certification project in 2021. It combined environmental monitoring, lighting automation, an alarm and a small LCD interface in a physical desktop enclosure.

> **Archive notice:** this repository preserves the original project after the prototype was disassembled. The firmware has not been retested on hardware since 2021, so it should be treated as a documented historical project rather than production-ready software.

![Smart Office prototype exterior](images/prototype-exterior.jpeg)

## What it does

- Displays the current date and time from a DS3231 real-time clock.
- Reads ambient light, temperature and humidity.
- Lets the user turn an LED lighting bank on or off manually.
- Offers an automation mode that reacts to low light and shows environmental alerts.
- Provides a configurable alarm that can be dismissed by bringing a hand within 20 cm of the ultrasonic sensor.
- Uses an infrared remote and a 20×4 I2C LCD as its interface.

## Hardware

The project was built around an Arduino/Genuino Uno, a breadboard and a battery-powered cardboard enclosure.

| Component | Purpose |
| --- | --- |
| Arduino/Genuino Uno | Main controller |
| HC-SR04 ultrasonic sensor | Detects a hand near the device to dismiss the alarm |
| DHT11 | Temperature and relative-humidity readings |
| LDR | Ambient-light reading |
| DS3231 RTC | Date and time |
| 20×4 I2C LCD | Status and menu display |
| IR receiver + remote | User input |
| Buzzer | Alarm feedback |
| LED bank | Desk-lighting output |

<p align="center">
  <img src="images/prototype-interior.jpeg" alt="Inside the Smart Office prototype" width="48%" />
  <img src="images/prototype-lid.jpeg" alt="Inside of the Smart Office lid" width="48%" />
</p>

## Firmware and wiring reference

The source of truth for this table is the preserved firmware in [`firmware/SmartOffice/SmartOffice.ino`](firmware/SmartOffice/SmartOffice.ino). The original certificate paper has an older wiring description that does not match the final code in every place.

| Uno pin | Connection |
| --- | --- |
| D2 | IR receiver data |
| D3 | DHT11 data |
| D10 | Buzzer |
| D11 | LED bank control |
| D12 | HC-SR04 `TRIG` |
| D13 | HC-SR04 `ECHO` |
| A0 | LDR analog output |
| A4 / A5 | Shared I2C bus: LCD and DS3231 (`SDA` / `SCL`) |

All modules also use the shared 5 V and GND rails. The light value shown by the code is the raw ADC reading from the LDR, not a calibrated lux measurement.

## Remote controls

<img src="images/ir-remote.jpeg" width=300 height=auto>

| Button | Action |
| --- | --- |
| `1` | Show date and time |
| `2` / `3` | Disable / enable the alarm |
| `4` | Show ambient-light reading and message |
| `5` / `6` | Turn the LED bank on / off when automation is disabled |
| `7` / `8` | Show temperature / humidity |
| `*` / `#` | Enable / disable automation |
| `OK` | Open alarm-time setup; confirm the selected time |
| Arrow keys | Adjust the alarm time: up/down for hour, right/left for minute |

`0` and `9` are not assigned in the preserved firmware.

## Running the firmware

1. Open [`firmware/SmartOffice/SmartOffice.ino`](firmware/SmartOffice/SmartOffice.ino) in the Arduino IDE.
2. Select an Arduino Uno-compatible board and the correct serial port.
3. Install the required libraries and upload the sketch.

The code uses `IRremote`, `LiquidCrystal_I2C`, `dht11` and a legacy `DS3231` library whose API provides `DS3231 rtc(SDA, SCL)` and `Time`. The first two can be found through the Arduino Library Manager ([IRremote](https://docs.arduino.cc/libraries/irremote/), [LiquidCrystal I2C](https://docs.arduino.cc/libraries/liquidcrystal-i2c/)). The DHT11 and DS3231 libraries used in 2021 were version-specific; a modern replacement may require small code changes.

Because the hardware is no longer available, this repository does not claim a current successful build or upload.

## Original documentation

The original Romanian certificate paper is preserved unchanged as [`docs/original-certificate-paper-ro.pdf`](docs/original-certificate-paper-ro.pdf). It contains the project rationale and the original technical description.

## Project context

Built in May 2021 for the Computer Science professional certification at Colegiul Național „Gheorghe Lazăr”, Bucharest.

## License

The firmware is available under the [MIT License](LICENSE). The original paper and prototype photographs are included for documentation; please ask before reusing them outside this project.
