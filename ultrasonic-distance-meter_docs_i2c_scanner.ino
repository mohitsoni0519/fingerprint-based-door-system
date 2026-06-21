/*
 * I2C Address Scanner
 * Upload this sketch to find the I2C address of your LCD module.
 * Open Serial Monitor at 9600 baud.
 * Common LCD addresses: 0x27 or 0x3F
 */

#include <Wire.h>

void setup() {
  Wire.begin();
  Serial.begin(9600);
  Serial.println(F("I2C Scanner — scanning..."));
}

void loop() {
  int devices = 0;
  for (byte addr = 1; addr < 127; addr++) {
    Wire.beginTransmission(addr);
    byte error = Wire.endTransmission();
    if (error == 0) {
      Serial.print(F("Device found at 0x"));
      if (addr < 16) Serial.print("0");
      Serial.println(addr, HEX);
      devices++;
    }
  }
  if (devices == 0) Serial.println(F("No I2C devices found"));
  Serial.println(F("--- scan done ---"));
  delay(3000);
}
