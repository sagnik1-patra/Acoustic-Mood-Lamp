// nano_neopixel_fft.ino
// Arduino Nano + MAX9814 mic on A0 + WS2812B on D6.

#include <arduinoFFT.h>
#include <Adafruit_NeoPixel.h>

#define PIN_NEOPIX 6
#define PIN_MIC    A0

#define NUM_PIXELS 16
Adafruit_NeoPixel strip(NUM_PIXELS, PIN_NEOPIX, NEO_GRB + NEO_KHZ800);

#define SAMPLES 256
#define SAMPLING_FREQ 4000
arduinoFFT FFT = arduinoFFT();

double vReal[SAMPLES];
double vImag[SAMPLES];

void setup() {
  strip.begin();
  strip.show();
  Serial.begin(115200);
}

void loop() {
  for (int i = 0; i < SAMPLES; i++) {
    vReal[i] = analogRead(PIN_MIC);
    vImag[i] = 0;
    delayMicroseconds(1000000 / SAMPLING_FREQ);
  }

  FFT.Windowing(vReal, SAMPLES, FFT_WIN_TYP_HAMMING, FFT_FORWARD);
  FFT.Compute(vReal, vImag, SAMPLES, FFT_FORWARD);
  FFT.ComplexToMagnitude(vReal, vImag, SAMPLES);

  double low = 0, mid = 0, high = 0;
  for (int i = 2; i < SAMPLES/2; i++) {
    if (i < 10) low += vReal[i];
    else if (i < 40) mid += vReal[i];
    else high += vReal[i];
  }

  uint8_t r = constrain(low / 50, 0, 255);
  uint8_t g = constrain(mid / 50, 0, 255);
  uint8_t b = constrain(high / 50, 0, 255);

  for (int p = 0; p < NUM_PIXELS; p++) {
    strip.setPixelColor(p, strip.Color(r, g, b));
  }
  strip.show();
}
