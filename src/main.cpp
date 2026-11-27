/*
 * Potentiometer on Serial Monitor
 * -------------------------------
 * Reads the pot wiper on Nanit port 10 pin 2 (P10_2)
 * and prints the value only when it changes.
 *
 * Wiring:
 *   Pot outer pin  -> GND
 *   Pot outer pin  -> +5V
 *   Pot center     -> P10_2
 *
 * Open PlatformIO Serial Monitor at 9600 baud.
 */

#include <NanitLib.h>

const int pot = P10_2;

// Ignore tiny ADC noise so the monitor is not flooded
const int CHANGE_THRESHOLD = 5;

void setup() {
  Nanit_Base_Start();
  pinMode(pot, INPUT);
  Serial.begin(9600);
}

void loop() {
  static int lastValue = -1;

  const int potValue = analogRead(pot);

  if (lastValue < 0 || abs(potValue - lastValue) >= CHANGE_THRESHOLD) {
    lastValue = potValue;
    Serial.println(potValue);
  }

  delay(100);
}
