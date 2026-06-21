# Bill of Materials (BOM)

## Core Components

| # | Component | Spec | Approx. Price (₹) | Where to Buy |
|---|---|---|---|---|
| 1 | Arduino Uno R3 | ATmega328P, 5V | ₹350 | Robu.in / Amazon |
| 2 | HC-SR04 Ultrasonic Sensor | 5V, 2–400 cm, 15° beam | ₹80 | Amazon / Robu.in / Flipkart |
| 3 | 16×2 LCD + I²C backpack | 5V, PCF8574 | ₹120 | Amazon / Robu.in |
| 4 | Green LED × 3 | 5mm, 20mA | ₹15 | Any electronics shop |
| 5 | Yellow LED × 1 | 5mm, 20mA | ₹5 | Any electronics shop |
| 6 | Red LED × 1 | 5mm, 20mA | ₹5 | Any electronics shop |
| 7 | 220 Ω resistor × 5 | 1/4W carbon film | ₹5 | Any electronics shop |
| 8 | Active buzzer (5V) | 12mm, 85dB | ₹20 | Robu.in / Amazon |
| 9 | Push button (momentary) | 6mm × 6mm | ₹5 | Any electronics shop |
| 10 | Breadboard | 830 points | ₹60 | Amazon / Robu.in |
| 11 | Jumper wires | Male-to-male pack | ₹50 | Amazon / Robu.in |
| 12 | USB cable (Type-A to B) | For Arduino power/programming | ₹80 | Amazon |

**Total estimated cost: ₹795**

## Optional Upgrades

| Component | Purpose | Approx. Cost |
|---|---|---|
| HC-05 Bluetooth module | Wireless serial to phone | ₹150 |
| SSD1306 OLED (128×64) | Upgrade from 16×2 LCD | ₹180 |
| DS3231 RTC module | Timestamps for data logging | ₹120 |
| SD card module | Save readings to CSV | ₹60 |
| ESP8266 NodeMCU | Wi-Fi + web dashboard | ₹200 |
| 9V battery + clip | Portable / untethered use | ₹50 |
| 3D-printed enclosure | Professional housing | ₹150 (filament) |

## Notes

- The **HC-SR04** operates at 5V. If using a 3.3V board (like ESP32 or Arduino Pro Mini 3.3V), add a voltage divider on the ECHO line (1kΩ + 2kΩ) to step 5V down to 3.3V, or use an HC-SR04P variant.
- The **TRIG pulse** must be at least 10µs wide. The sketch uses `delayMicroseconds(10)` to ensure this.
- Minimum reliable range of the HC-SR04 is approximately **2 cm** — closer objects may give erratic readings.
- Maximum reliable range in practice is around **200–250 cm** outdoors; the datasheet claims 400 cm under ideal conditions.
- For the **LED bar graph**, any 5mm LEDs work. Using different colours (green, green, yellow, orange, red) gives the best intuitive proximity feedback.
