const int STEP_PIN = 3;
const int DIR_PIN  = 4;
const int POT_PIN  = A0;

const int MICROSTEPS = 16;
const int STEPS_PER_REV = 200 * MICROSTEPS;
const int MAX_RPM = 60;
const int POT_STOP = 100;
const int POT_START = 140;

void setup() {
  pinMode(STEP_PIN, OUTPUT);
  pinMode(DIR_PIN, OUTPUT);
  pinMode(LED_BUILTIN, OUTPUT);

  digitalWrite(DIR_PIN, HIGH);
  digitalWrite(STEP_PIN, LOW);

  Serial.begin(115200);
}

void loop() {
  static unsigned long last_step_us = 0;
  static unsigned long last_analog_ms = 0;
  static unsigned long last_print_ms = 0;
  static int rpm = 0;
  static unsigned long period_us = 0;

  unsigned long now_ms = millis();
  if ((now_ms - last_analog_ms) >= 20UL) {
    last_analog_ms = now_ms;
    rpm = rpmFromRaw(analogRead(POT_PIN));
    if (rpm > 0) {
      period_us = 60000000UL / ((unsigned long)rpm * STEPS_PER_REV);
      if (period_us < 20UL) {
        period_us = 20UL;
      }
    }
  }

  if ((now_ms - last_print_ms) >= 500UL) {
    last_print_ms = now_ms;
    Serial.print("A0 ");
    Serial.print(analogRead(POT_PIN));
    Serial.print("  RPM ");
    Serial.println(rpm);
  }

  if (rpm <= 0) {
    digitalWrite(STEP_PIN, LOW);
    digitalWrite(LED_BUILTIN, LOW);
    return;
  }

  unsigned long now_us = micros();
  if ((now_us - last_step_us) >= period_us) {
    last_step_us = now_us;
    digitalWrite(STEP_PIN, HIGH);
    delayMicroseconds(2);
    digitalWrite(STEP_PIN, LOW);
  }
}

static int rpmFromRaw(int raw) {
  static int moving = 0;

  if (moving == 0) {
    if (raw < POT_START) {
      return 0;
    }
    moving = 1;
  } else if (raw < POT_STOP) {
    moving = 0;
    return 0;
  }

  return map(raw, POT_STOP, 1023, 1, MAX_RPM);
}
