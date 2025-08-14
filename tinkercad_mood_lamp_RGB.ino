// tinkercad_mood_lamp_RGB.ino
// Sim-only version: Pot on A0 acts like sound amplitude, RGB LED on 9/10/11.
// Modes: 0=Calm, 1=Party, 2=Reading (toggle with button on D2->GND).

const int PIN_R = 9;
const int PIN_G = 10;
const int PIN_B = 11;

const int PIN_MODE_BTN = 2;
const int PIN_SOUND = A0;
const int PIN_BRIGHT = A1;

const float ENV_ALPHA = 0.15f;
const float B1_ALPHA = 0.05f;
const float B2_ALPHA = 0.10f;
const float B3_ALPHA = 0.20f;

volatile uint8_t modeIndex = 0;

float envSmooth = 0.0f;
float b1 = 0.0f, b2 = 0.0f, b3 = 0.0f;

void onModeButton() {
  static uint32_t lastInt = 0;
  uint32_t now = millis();
  if (now - lastInt > 250) {
    modeIndex = (modeIndex + 1) % 3;
  }
  lastInt = now;
}

void setup() {
  pinMode(PIN_R, OUTPUT);
  pinMode(PIN_G, OUTPUT);
  pinMode(PIN_B, OUTPUT);

  pinMode(PIN_MODE_BTN, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(PIN_MODE_BTN), onModeButton, FALLING);
}

uint8_t applyBrightness(uint8_t value, uint8_t master) {
  return (uint16_t)value * master / 255;
}

void setRGB(uint8_t r, uint8_t g, uint8_t b) {
  analogWrite(PIN_R, r);
  analogWrite(PIN_G, g);
  analogWrite(PIN_B, b);
}

void loop() {
  uint16_t braw = analogRead(PIN_BRIGHT);
  uint8_t master = map(braw, 0, 1023, 50, 255);

  int a = analogRead(PIN_SOUND);
  float amp = a / 1023.0f;
  envSmooth = ENV_ALPHA * amp + (1.0f - ENV_ALPHA) * envSmooth;
  b1 = B1_ALPHA * amp + (1.0f - B1_ALPHA) * b1;
  b2 = B2_ALPHA * amp + (1.0f - B2_ALPHA) * b2;
  b3 = B3_ALPHA * amp + (1.0f - B3_ALPHA) * b3;

  uint8_t r = 0, g = 0, bl = 0;
  if (modeIndex == 0) {
    float warm = constrain(0.3f + envSmooth * 0.7f, 0.0f, 1.0f);
    r = warm * 255;
    g = warm * 200;
    bl = warm * 40;
  } else if (modeIndex == 1) {
    float Rf = constrain(b1 * 1.4f, 0.0f, 1.0f);
    float Gf = constrain(b2 * 1.4f, 0.0f, 1.0f);
    float Bf = constrain(b3 * 1.4f, 0.0f, 1.0f);
    r = (Rf + envSmooth * 0.15f) * 255;
    g = (Gf + envSmooth * 0.15f) * 255;
    bl = (Bf + envSmooth * 0.15f) * 255;
  } else {
    float base = 0.4f + envSmooth * 0.4f;
    r = base * 255;
    g = base * 255;
    bl = base * 255;
  }

  r = applyBrightness(r, master);
  g = applyBrightness(g, master);
  bl = applyBrightness(bl, master);
  setRGB(r, g, bl);
  delay(10);
}
