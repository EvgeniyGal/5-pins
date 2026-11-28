/*
 * Potentiometer → LEDs + buzzer
 * -----------------------------
 * Pot on P10_2 controls:
 *   - which LED is on (by range)
 *   - buzzer pitch and beep rate
 *
 * Wiring:
 *   Pot center -> P10_2  (outers: GND and +5V)
 *   Green LED  -> P3_2
 *   Yellow LED -> P3_3
 *   Red LED    -> P3_1  (Nanit PE6; needs MegaCore pin 71, or register access)
 *   Buzzer (+) -> P6_1
 *   Buzzer (-) -> GND
 *
 * LED ranges (of 0..1023):
 *   0    .. 33.3%  -> green
 *   33.3 .. 66.6%  -> yellow
 *   66.6 .. 100%   -> red
 */

#include <NanitLib.h>
#include <avr/io.h>

const uint8_t POT_PIN = P10_2;
const uint8_t LED_GREEN = P3_2;
const uint8_t LED_YELLOW = P3_3;
const uint8_t BUZZER_PIN = P6_1;

// P3_1 is PE6 on Nanit (not on stock Arduino Mega pinout)
#ifdef MEGACORE
const uint8_t LED_RED = P3_1;
#else
// Drive PE6 directly when MegaCore / Nanit core is not installed
void redLedBegin() { DDRE |= _BV(6); }
void redLedWrite(bool on) {
  if (on) {
    PORTE |= _BV(6);
  } else {
    PORTE &= ~_BV(6);
  }
}
#endif

const int ADC_MAX = 1023;
const int THRESH_GREEN_MAX = (ADC_MAX * 333L) / 1000;  // ~33.3%
const int THRESH_YELLOW_MAX = (ADC_MAX * 666L) / 1000; // ~66.6%

// Buzzer: map pot → pitch and beep interval
const unsigned int TONE_MIN_HZ = 200;
const unsigned int TONE_MAX_HZ = 2000;
const unsigned long BEEP_GAP_MAX_MS = 800; // slow beeps at low pot
const unsigned long BEEP_GAP_MIN_MS = 80;  // fast beeps at high pot
const unsigned long BEEP_ON_MS = 40;

enum LedZone : uint8_t { ZONE_GREEN, ZONE_YELLOW, ZONE_RED };

LedZone zoneFromPot(int potValue) {
  if (potValue <= THRESH_GREEN_MAX) {
    return ZONE_GREEN;
  }
  if (potValue <= THRESH_YELLOW_MAX) {
    return ZONE_YELLOW;
  }
  return ZONE_RED;
}

void setLeds(LedZone zone) {
  digitalWrite(LED_GREEN, zone == ZONE_GREEN ? HIGH : LOW);
  digitalWrite(LED_YELLOW, zone == ZONE_YELLOW ? HIGH : LOW);
#ifdef MEGACORE
  digitalWrite(LED_RED, zone == ZONE_RED ? HIGH : LOW);
#else
  redLedWrite(zone == ZONE_RED);
#endif
}

void updateBuzzer(int potValue) {
  static unsigned long phaseStartMs = 0;
  static bool beepOn = false;

  const unsigned int freq =
      map(potValue, 0, ADC_MAX, TONE_MIN_HZ, TONE_MAX_HZ);
  const unsigned long gapMs =
      map(potValue, 0, ADC_MAX, BEEP_GAP_MAX_MS, BEEP_GAP_MIN_MS);

  const unsigned long now = millis();
  const unsigned long phaseLen = beepOn ? BEEP_ON_MS : gapMs;

  if (now - phaseStartMs >= phaseLen) {
    phaseStartMs = now;
    beepOn = !beepOn;
    if (beepOn) {
      tone(BUZZER_PIN, freq);
    } else {
      noTone(BUZZER_PIN);
    }
  } else if (beepOn) {
    // Keep pitch in sync while the beep is sounding
    tone(BUZZER_PIN, freq);
  }
}

void setup() {
  Nanit_Base_Start();

  pinMode(POT_PIN, INPUT);
  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_YELLOW, OUTPUT);
#ifdef MEGACORE
  pinMode(LED_RED, OUTPUT);
#else
  redLedBegin();
#endif
  pinMode(BUZZER_PIN, OUTPUT);

  Serial.begin(NANIT_SERIAL_SPEED);
  Serial.println(F("Pot -> LEDs + buzzer"));
  Serial.println(F("P10_2 pot | P3_2 green | P3_3 yellow | P3_1 red | P6_1 buzz"));
}

void loop() {
  static int lastPrinted = -1;
  static LedZone lastZone = ZONE_GREEN;

  const int potValue = analogRead(POT_PIN);
  const LedZone zone = zoneFromPot(potValue);

  setLeds(zone);
  updateBuzzer(potValue);

  if (lastPrinted < 0 || abs(potValue - lastPrinted) >= 5 || zone != lastZone) {
    lastPrinted = potValue;
    lastZone = zone;
    Serial.print(F("Pot: "));
    Serial.print(potValue);
    Serial.print(F("  LED: "));
    if (zone == ZONE_GREEN) {
      Serial.print(F("GREEN"));
    } else if (zone == ZONE_YELLOW) {
      Serial.print(F("YELLOW"));
    } else {
      Serial.print(F("RED"));
    }
    Serial.print(F("  tone: "));
    Serial.print(map(potValue, 0, ADC_MAX, TONE_MIN_HZ, TONE_MAX_HZ));
    Serial.println(F(" Hz"));
  }

  delay(10);
}
