/*
 * Mini piano
 * ----------
 * Four buttons play notes C D E F on a piezo buzzer.
 *
 * Wiring (internal pull-up, button to GND):
 *   Button 1 (C) -> P3_1
 *   Button 2 (D) -> P3_2
 *   Button 3 (E) -> P3_3
 *   Button 4 (F) -> P3_4
 *   Buzzer (+)   -> P6_1
 *   Buzzer (-)   -> GND
 */

#include <NanitLib.h>
#include <avr/io.h>

const uint8_t BUZZER_PIN = P6_1;
const uint8_t BTN_D = P3_2;
const uint8_t BTN_E = P3_3;
const uint8_t BTN_F = P3_4;

// C4 D4 E4 F4 (Hz)
const unsigned int NOTE_C = 262;
const unsigned int NOTE_D = 294;
const unsigned int NOTE_E = 330;
const unsigned int NOTE_F = 349;

#ifdef MEGACORE
const uint8_t BTN_C = P3_1;
bool buttonCPressed() { return digitalRead(BTN_C) == LOW; }
void buttonCBegin() { pinMode(BTN_C, INPUT_PULLUP); }
#else
// P3_1 = PE6 on Nanit (not in stock Arduino Mega pinout)
bool buttonCPressed() { return (PINE & _BV(6)) == 0; }
void buttonCBegin() {
  DDRE &= ~_BV(6);  // input
  PORTE |= _BV(6);  // pull-up
}
#endif

bool buttonPressed(uint8_t pin) { return digitalRead(pin) == LOW; }

void setup() {
  Nanit_Base_Start();

  buttonCBegin();
  pinMode(BTN_D, INPUT_PULLUP);
  pinMode(BTN_E, INPUT_PULLUP);
  pinMode(BTN_F, INPUT_PULLUP);
  pinMode(BUZZER_PIN, OUTPUT);

  Serial.begin(NANIT_SERIAL_SPEED);
  Serial.println(F("Piano ready: 1=C 2=D 3=E 4=F"));
}

void loop() {
  static int lastNote = -1;
  int note = -1;
  const char *name = nullptr;

  // Priority if several keys held: C > D > E > F
  if (buttonCPressed()) {
    note = NOTE_C;
    name = "C";
  } else if (buttonPressed(BTN_D)) {
    note = NOTE_D;
    name = "D";
  } else if (buttonPressed(BTN_E)) {
    note = NOTE_E;
    name = "E";
  } else if (buttonPressed(BTN_F)) {
    note = NOTE_F;
    name = "F";
  }

  if (note >= 0) {
    tone(BUZZER_PIN, note);
  } else {
    noTone(BUZZER_PIN);
  }

  if (note != lastNote) {
    lastNote = note;
    if (name != nullptr) {
      Serial.print(F("Note: "));
      Serial.println(name);
    } else {
      Serial.println(F("Note: -"));
    }
  }

  delay(10);
}
