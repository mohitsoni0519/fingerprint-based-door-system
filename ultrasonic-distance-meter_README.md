# 📏 Ultrasonic Distance Meter

An Arduino-based distance measurement tool using the **HC-SR04 ultrasonic sensor**. Displays real-time readings on a 16×2 LCD in both cm and inches, with a 5-LED proximity bar graph and an optional proximity buzzer alarm.

---

## 📌 Features

- **Real-time distance measurement** — updates every 200 ms
- **Dual unit display** — toggle between cm and ft/in with a push button
- **5-LED bar graph** — visual proximity indicator (green → red as object gets closer)
- **Proximity buzzer alarm** — beeps faster as object approaches within 10 cm
- **Zone labels** on LCD — Very far / Far / Medium / Near / Close / VERY CLOSE!
- **Serial Monitor logging** — CSV-format output for data capture or graphing
- **Startup animation** — LED sweep on power-on
- **Custom LCD characters** — arrow and unit glyphs

---

## 🔧 Hardware Required

| Component | Quantity | Notes |
|---|---|---|
| Arduino Uno / Nano | 1 | Any ATmega328P board |
| HC-SR04 Ultrasonic Sensor | 1 | Range: 2 cm – 400 cm |
| 16×2 LCD with I²C backpack | 1 | PCF8574 adapter (0x27 or 0x3F) |
| Green LED | 3 | Bar graph (far zones) |
| Yellow LED | 1 | Bar graph (mid zone) |
| Red LED | 1 | Bar graph (close zone) |
| 220 Ω resistors | 5 | One per LED |
| Active buzzer (5V) | 1 | Proximity alarm |
| Push button (momentary) | 1 | Unit toggle (cm/inch) |
| Breadboard + jumper wires | — | |
| USB cable / 9V adapter | 1 | Power |

**Estimated cost: ₹400 – ₹700** (India) / $6 – $10 (US)

---

## ⚡ Wiring

```
HC-SR04 Sensor
  VCC  ──► 5V
  GND  ──► GND
  TRIG ──► D9
  ECHO ──► D10

LED Bar Graph (left = far, right = close)
  D2 ──► 220Ω ──► Green LED  (≤100 cm)
  D3 ──► 220Ω ──► Green LED  (≤60 cm)
  D4 ──► 220Ω ──► Yellow LED (≤30 cm)
  D5 ──► 220Ω ──► Orange LED (≤15 cm)
  D6 ──► 220Ω ──► Red LED    (≤5 cm)
  All LED cathodes ──► GND

Buzzer
  D7 ──► Buzzer (+)
         Buzzer (-) ──► GND

Unit Toggle Button
  D8 ──► Button ──► GND  (INPUT_PULLUP, no resistor needed)

LCD (I²C)
  A4 ──► SDA
  A5 ──► SCL
  5V ──► VCC
  GND──► GND
```

---

## 📚 Library Required

Install via **Arduino IDE → Sketch → Include Library → Manage Libraries**:

| Library | Author | Install name |
|---|---|---|
| LiquidCrystal_I2C | Frank de Brabander | `LiquidCrystal I2C` |

---

## 🚀 Getting Started

### 1. Clone the repository
```bash
git clone https://github.com/<your-username>/ultrasonic-distance-meter.git
cd ultrasonic-distance-meter
```

### 2. Open in Arduino IDE
Open `src/ultrasonic_distance_meter.ino`.

### 3. Install the library
See Libraries section above.

### 4. Upload
Select your board and port, then click **Upload** (Ctrl+U).

### 5. Open Serial Monitor
Set baud rate to **9600**. You'll see live distance readings in CSV format.

---

## 🕹️ Usage

| Action | Result |
|---|---|
| Power on | LED sweep animation, splash screen |
| Object in range | LCD shows distance + zone label, LEDs light up |
| Press unit button | Toggle between cm and ft/in display |
| Object within 10 cm | Buzzer beeps (faster as it gets closer) |
| Object out of range | LCD shows "Out of range" |

---

## 📐 How It Works

The HC-SR04 works by timing an ultrasonic pulse round-trip:

```
1. Arduino pulls TRIG pin HIGH for 10 µs
2. Sensor emits 8 × 40 kHz ultrasonic pulses
3. Pulses bounce off the object and return
4. Sensor holds ECHO pin HIGH for the duration of round-trip travel
5. Arduino reads pulse width with pulseIn()
6. Distance = duration (µs) ÷ 58.2  →  result in centimetres
```

Speed of sound ≈ 343 m/s = 0.0343 cm/µs. Round-trip means we divide by 2:
`distance = (duration × 0.0343) / 2 = duration / 58.2`

---

## 📁 Project Structure

```
ultrasonic-distance-meter/
├── src/
│   └── ultrasonic_distance_meter.ino   # Main Arduino sketch
├── docs/
│   ├── wiring_diagram.md               # Detailed pin mapping
│   ├── component_list.md               # BOM with prices
│   └── i2c_scanner.ino                 # LCD address finder
├── schematics/
│   └── circuit_diagram.png             # Add your Fritzing image here
├── images/
│   └── demo.jpg                        # Add your project photo here
├── LICENSE
└── README.md
```

---

## ⚙️ Configuration

Edit these `#define` values at the top of the sketch:

```cpp
#define MAX_DISTANCE_CM    400    // ignore readings beyond this
#define MIN_DISTANCE_CM    2      // ignore readings below this
#define SAMPLE_INTERVAL    200    // ms between readings (lower = faster)
#define ALARM_DISTANCE_CM  10     // buzzer triggers within this range
```

LED bar thresholds (cm) — customise the zone boundaries:
```cpp
const int LED_THRESHOLDS[5] = {100, 60, 30, 15, 5};
```

---

## 📊 Serial Monitor Output

Open Serial Monitor at **9600 baud** to see CSV-format output:

```
=== Ultrasonic Distance Meter ===
25.3 cm, 9.96 in, Near
24.8 cm, 9.76 in, Near
12.1 cm, 4.76 in, Close
4.2 cm, 1.65 in, VERY CLOSE!
OUT_OF_RANGE, -, -
```

You can paste this into Excel or Google Sheets to plot a distance graph.

---

## 🛠️ Troubleshooting

| Symptom | Likely cause | Fix |
|---|---|---|
| LCD shows nothing | Wrong I²C address | Run `docs/i2c_scanner.ino`, update address in line 42 |
| Always "Out of range" | ECHO/TRIG swapped | Swap D9 and D10 connections |
| Reading jumps erratically | No stable surface to reflect off | Aim at a flat perpendicular surface |
| Buzzer won't stop | Object stuck in alarm zone | Move object away or increase `ALARM_DISTANCE_CM` |
| Readings in wrong units | Unit button not working | Check button wired to GND and D8 |

---

## 🗺️ Future Improvements

- [ ] OLED display (SSD1306) for a cleaner, higher-res readout
- [ ] Bluetooth serial (HC-05) — stream readings to a phone app
- [ ] Data logging to SD card with timestamp (DS3231 RTC)
- [ ] Moving average filter to smooth noisy readings
- [ ] Web dashboard via ESP8266 / NodeMCU
- [ ] 3D-printed enclosure with sensor mount and diffused LED window
- [ ] Auto-ranging: switch between mm, cm, and m automatically

---

## 👤 Author

Made with ❤️ and an Arduino.  
Fork, improve, and share!

---

## 📄 License

MIT License — see [LICENSE](LICENSE) for details.
