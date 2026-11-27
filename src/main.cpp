/*
 * Button state on Serial Monitor
 * ------------------------------
 * Reads a button on Nanit port 3 pin 3 (P3_3)
 * and prints PRESSED / RELEASED over Serial.
 *
 * Wiring (external pull-down):
 *   GND -> resistor -> P3_3
 *   P3_3 -> button -> +5V
 *
 * Pressed = HIGH, released = LOW.
 * Open PlatformIO Serial Monitor at 9600 baud.
 */

#include <NanitLib.h>

const uint8_t BUTTON_PIN = P3_3;

void setup() {
  Nanit_Base_Start();

  Serial.begin(NANIT_SERIAL_SPEED);
  while (!Serial) {
    ; // wait for USB serial (Mega with native USB adapters)
  }

  // External pull-down resistor: do not enable internal pull-up
  pinMode(BUTTON_PIN, INPUT);

  Serial.println(F("Button monitor ready (P3_3)"));
  Serial.println(F("Press the button..."));
}

void loop() {
  static bool lastPressed = false;
  static unsigned long pressCount = 0;
  static unsigned long releaseCount = 0;

  // Pull-down: pressed when pin is HIGH
  const bool pressed = (digitalRead(BUTTON_PIN) == HIGH);

  if (pressed != lastPressed) {
    lastPressed = pressed;

    if (pressed) {
      pressCount++;
      Serial.print(F("Button: PRESSED #"));
      Serial.println(pressCount);
    } else {
      releaseCount++;
      Serial.print(F("Button: RELEASED #"));
      Serial.println(releaseCount);
    }
  }

  delay(20); // simple debounce
}
