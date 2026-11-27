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

  // Pull-down: pressed when pin is HIGH
  const bool pressed = (digitalRead(BUTTON_PIN) == HIGH);

  if (pressed != lastPressed) {
    lastPressed = pressed;
    Serial.print(F("Button: "));
    Serial.println(pressed ? F("PRESSED") : F("RELEASED"));
  }

  delay(20); // simple debounce
}
