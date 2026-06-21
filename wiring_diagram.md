# Wiring Diagram Notes

## Pin Mapping Summary

| Arduino Pin | Connected To | Direction |
|---|---|---|
| D2 | Green LED 1 → 220Ω → GND | OUTPUT |
| D3 | Green LED 2 → 220Ω → GND | OUTPUT |
| D4 | Yellow LED → 220Ω → GND | OUTPUT |
| D5 | Orange LED → 220Ω → GND | OUTPUT |
| D6 | Red LED → 220Ω → GND | OUTPUT |
| D7 | Buzzer (+) | OUTPUT |
| D8 | Unit Button → GND | INPUT_PULLUP |
| D9 | HC-SR04 TRIG | OUTPUT |
| D10 | HC-SR04 ECHO | INPUT |
| A4 | LCD SDA | I²C |
| A5 | LCD SCL | I²C |
| 5V | HC-SR04 VCC, LCD VCC | Power |
| GND | All GND lines | Ground |

## HC-SR04 Connection Detail

```
HC-SR04 Module
┌─────────────┐
│  VCC  TRIG  │
│   ●    ●    │   VCC  → Arduino 5V
│  GND  ECHO  │   TRIG → Arduino D9
│   ●    ●    │   ECHO → Arduino D10
└─────────────┘   GND  → Arduino GND
```

> Note: Never connect ECHO directly to a 3.3V board — the HC-SR04 outputs 5V on ECHO. Use a voltage divider for non-5V boards.

## LED Bar Graph Wiring

```
D2 ──► [220Ω] ──► Green  LED (+) ──► GND     (≤ 100 cm)
D3 ──► [220Ω] ──► Green  LED (+) ──► GND     (≤  60 cm)
D4 ──► [220Ω] ──► Yellow LED (+) ──► GND     (≤  30 cm)
D5 ──► [220Ω] ──► Orange LED (+) ──► GND     (≤  15 cm)
D6 ──► [220Ω] ──► Red    LED (+) ──► GND     (≤   5 cm)
```

LEDs light up progressively — as the object gets closer, more LEDs turn on from right to left.

## Button Wiring

```
D8 ──► [Button] ──► GND
```

Uses Arduino's internal pull-up resistor (`INPUT_PULLUP`). No external resistor needed. Button press reads LOW.

## LCD I²C Wiring

```
Arduino A4 (SDA) ──► LCD SDA
Arduino A5 (SCL) ──► LCD SCL
Arduino 5V       ──► LCD VCC
Arduino GND      ──► LCD GND
```

If the LCD shows nothing, run `docs/i2c_scanner.ino` to find the correct I²C address (usually 0x27 or 0x3F) and update line 42 of the main sketch.

## Power Requirements

| Component | Current draw |
|---|---|
| Arduino Uno | ~50 mA |
| HC-SR04 | ~15 mA |
| LCD (backlight on) | ~25 mA |
| 5 LEDs (all on) | ~75 mA (15mA each) |
| Buzzer | ~30 mA |
| **Total worst case** | **~195 mA** |

USB port (500 mA) is sufficient. A 9V/1A wall adapter via the Arduino barrel jack works for standalone use.
