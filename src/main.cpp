/*
 * Button + buzzer
 * ---------------
 * Button on P3_2 plays a short tone on the buzzer (P3_3)
 * and logs press/release counts on Serial.
 *
 * Wiring (Nanit port 3):
 *   P3_2 -> button -> GND        (internal pull-up)
 *   P3_3 -> piezo buzzer (+)
 *   GND  -> piezo buzzer (-)
 *
 * Open PlatformIO Serial Monitor at 9600 baud.
 */

#include <NanitLib.h>

const uint8_t BUTTON_PIN = P3_2;
const uint8_t BUZZER_PIN = P3_3;

// Short click beep
const unsigned int BEEP_FREQ_HZ = 1000;
const unsigned long BEEP_MS = 150;

void playClickSound() {
  tone(BUZZER_PIN, BEEP_FREQ_HZ, BEEP_MS);
}

void setup() {
  Nanit_Base_Start();

  Serial.begin(NANIT_SERIAL_SPEED);
  while (!Serial) {
    ; // wait for USB serial
  }

  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  Serial.println(F("Button+buzzer ready (P3_2 button, P3_3 buzzer)"));
  Serial.println(F("Press the button..."));
}

void loop() {
  static bool lastPressed = false;
  static unsigned long pressCount = 0;
  static unsigned long releaseCount = 0;

  // INPUT_PULLUP: pressed when pin is LOW
  const bool pressed = (digitalRead(BUTTON_PIN) == LOW);

  if (pressed != lastPressed) {
    lastPressed = pressed;

    if (pressed) {
      pressCount++;
      playClickSound();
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
