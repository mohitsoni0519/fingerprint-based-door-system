/*
 * Ultrasonic Distance Meter
 * --------------------------
 * Measures distance using the HC-SR04 sensor and displays it on
 * a 16x2 LCD. A 5-LED bar graph shows proximity visually.
 * Readings are also printed to the Serial Monitor.
 *
 * Hardware:
 *   - Arduino Uno / Nano
 *   - HC-SR04 Ultrasonic Sensor
 *   - 16x2 LCD with I2C backpack (PCF8574)
 *   - 5x LEDs (Green x3, Yellow x1, Red x1) + 220Ω resistors
 *   - Active Buzzer (optional proximity alarm)
 *   - Push button (unit toggle: cm / inch)
 *
 * Wiring:
 *   HC-SR04 TRIG  → D9
 *   HC-SR04 ECHO  → D10
 *   LED 1 (Green) → D2  (farthest zone)
 *   LED 2 (Green) → D3
 *   LED 3 (Yellow)→ D4
 *   LED 4 (Orange)→ D5
 *   LED 5 (Red)   → D6  (closest zone)
 *   Buzzer        → D7
 *   Unit Button   → D8  (INPUT_PULLUP, other terminal to GND)
 *   LCD SDA       → A4
 *   LCD SCL       → A5
 *
 * Libraries:
 *   LiquidCrystal_I2C  (Frank de Brabander)
 */

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ─── Pin Definitions ──────────────────────────────────────────────────────────
#define TRIG_PIN      9
#define ECHO_PIN      10
#define BUZZER_PIN    7
#define UNIT_BUTTON   8

const int LED_PINS[5] = {2, 3, 4, 5, 6};  // bar graph LEDs (near → far)

// ─── Constants ────────────────────────────────────────────────────────────────
#define MAX_DISTANCE_CM   400     // HC-SR04 reliable max range
#define MIN_DISTANCE_CM   2       // HC-SR04 minimum reliable range
#define TIMEOUT_US        25000   // 400cm × 58.2µs/cm ≈ 23280µs → 25ms safe limit
#define SAMPLE_INTERVAL   200     // ms between readings
#define DEBOUNCE_DELAY    200     // ms for button debounce
#define ALARM_DISTANCE_CM 10      // buzz when closer than this

// LED bar thresholds (cm) — lights up progressively as object approaches
const int LED_THRESHOLDS[5] = {100, 60, 30, 15, 5};

// ─── Objects ──────────────────────────────────────────────────────────────────
LiquidCrystal_I2C lcd(0x27, 16, 2);

// ─── Custom LCD characters ────────────────────────────────────────────────────
byte arrowChar[8] = {
  0b00100, 0b00100, 0b00100, 0b10101,
  0b01110, 0b00100, 0b00000, 0b00000
};
byte cmChar[8] = {
  0b01010, 0b01010, 0b00000, 0b01110,
  0b10000, 0b10000, 0b01110, 0b00000
};

// ─── State ────────────────────────────────────────────────────────────────────
bool    showInches   = false;
float   lastDistance = -1;
unsigned long lastMeasure = 0;

// ─────────────────────────────────────────────────────────────────────────────
void setup() {
  Serial.begin(9600);

  // Sensor pins
  pinMode(TRIG_PIN,  OUTPUT);
  pinMode(ECHO_PIN,  INPUT);

  // LED bar + buzzer
  for (int i = 0; i < 5; i++) pinMode(LED_PINS[i], OUTPUT);
  pinMode(BUZZER_PIN,  OUTPUT);
  pinMode(UNIT_BUTTON, INPUT_PULLUP);

  // LCD setup
  lcd.init();
  lcd.backlight();
  lcd.createChar(0, arrowChar);
  lcd.createChar(1, cmChar);

  // Splash screen
  lcd.setCursor(0, 0);
  lcd.print("Ultrasonic Meter");
  lcd.setCursor(0, 1);
  lcd.print("  v1.0  Ready  ");
  ledStartupAnimation();
  delay(1500);
  lcd.clear();

  Serial.println(F("=== Ultrasonic Distance Meter ==="));
  Serial.println(F("Press unit button to toggle cm/inch"));
  Serial.println(F("Distance(cm), Distance(in), Zone"));
}

// ─────────────────────────────────────────────────────────────────────────────
void loop() {
  // Unit toggle button
  if (digitalRead(UNIT_BUTTON) == LOW) {
    delay(DEBOUNCE_DELAY);
    if (digitalRead(UNIT_BUTTON) == LOW) {
      showInches = !showInches;
      lcd.clear();
    }
  }

  // Measure at regular interval
  if (millis() - lastMeasure >= SAMPLE_INTERVAL) {
    lastMeasure = millis();

    float distCm = measureDistance();
    updateDisplay(distCm);
    updateLEDBar(distCm);
    handleBuzzer(distCm);
    logSerial(distCm);
  }
}

// ─── Measurement ─────────────────────────────────────────────────────────────
/*
 * Sends a 10µs TRIG pulse and measures the returning ECHO pulse width.
 * Distance (cm) = pulse duration (µs) / 58.2
 * Returns -1 for out-of-range readings.
 */
float measureDistance() {
  // Clear trigger
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  // 10µs trigger pulse
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Read echo
  long duration = pulseIn(ECHO_PIN, HIGH, TIMEOUT_US);

  if (duration == 0) return -1;  // timeout = out of range

  float distance = duration / 58.2;

  if (distance < MIN_DISTANCE_CM || distance > MAX_DISTANCE_CM) return -1;

  return distance;
}

// ─── Display ─────────────────────────────────────────────────────────────────
void updateDisplay(float distCm) {
  lcd.setCursor(0, 0);

  if (distCm < 0) {
    lcd.print("Out of range    ");
    lcd.setCursor(0, 1);
    lcd.print("                ");
    return;
  }

  if (showInches) {
    float inches = distCm / 2.54;
    int   feet   = (int)(inches / 12);
    float rem    = inches - feet * 12;

    lcd.print("Dist: ");
    if (feet > 0) {
      lcd.print(feet);
      lcd.print("ft ");
      lcd.print(rem, 1);
      lcd.print("in  ");
    } else {
      lcd.print(inches, 1);
      lcd.print(" in     ");
    }
  } else {
    lcd.print("Dist: ");
    lcd.print(distCm, 1);
    lcd.print(" cm     ");
  }

  // Line 2: proximity zone label
  lcd.setCursor(0, 1);
  lcd.write(byte(0));  // arrow char
  lcd.print(" ");
  lcd.print(getZoneLabel(distCm));
  lcd.print("          ");
}

String getZoneLabel(float cm) {
  if (cm < 0)   return "No signal";
  if (cm < 5)   return "VERY CLOSE!";
  if (cm < 15)  return "Close";
  if (cm < 30)  return "Near";
  if (cm < 60)  return "Medium";
  if (cm < 100) return "Far";
  return "Very far";
}

// ─── LED Bar Graph ────────────────────────────────────────────────────────────
/*
 * Lights LEDs from right (LED 5, red) to left (LED 1, green)
 * as the object gets closer. Each LED represents a distance zone.
 */
void updateLEDBar(float cm) {
  for (int i = 0; i < 5; i++) {
    if (cm > 0 && cm <= LED_THRESHOLDS[i]) {
      digitalWrite(LED_PINS[i], HIGH);
    } else {
      digitalWrite(LED_PINS[i], LOW);
    }
  }
}

// ─── Proximity Alarm ──────────────────────────────────────────────────────────
void handleBuzzer(float cm) {
  if (cm > 0 && cm <= ALARM_DISTANCE_CM) {
    // Beep rate increases as object gets closer
    int beepInterval = map((int)cm, 0, ALARM_DISTANCE_CM, 80, 300);
    tone(BUZZER_PIN, 1000, beepInterval / 2);
  } else {
    noTone(BUZZER_PIN);
  }
}

// ─── Serial Log ───────────────────────────────────────────────────────────────
void logSerial(float cm) {
  if (cm < 0) {
    Serial.println(F("OUT_OF_RANGE, -, -"));
    return;
  }
  float inches = cm / 2.54;
  Serial.print(cm, 1);
  Serial.print(F(" cm, "));
  Serial.print(inches, 2);
  Serial.print(F(" in, "));
  Serial.println(getZoneLabel(cm));
}

// ─── Startup LED Animation ───────────────────────────────────────────────────
void ledStartupAnimation() {
  for (int i = 0; i < 5; i++) {
    digitalWrite(LED_PINS[i], HIGH);
    delay(100);
  }
  for (int i = 4; i >= 0; i--) {
    digitalWrite(LED_PINS[i], LOW);
    delay(100);
  }
}
