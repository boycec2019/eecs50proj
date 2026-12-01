#include <math.h>

const int VB0 = 6; // LSB
const int VB1 = 5;
const int VB2 = 4;
const int VB3 = 3; // MSB

// --- Waveform Selector ---
enum Waveform {
  WAVE_SINE,
  WAVE_SQUARE,
  WAVE_SAWTOOTH,
  WAVE_SINC
};

// Change this variable to toggle waveforms:
// Options: WAVE_SINE, WAVE_SQUARE, WAVE_SAWTOOTH, WAVE_SINC
const Waveform WAVE_TYPE = WAVE_SINE;

const int SAMPLES = 64; // 64 samples gives smooth definition for the sinc pulse
int waveTable[SAMPLES];

void setup() {
  pinMode(VB0, OUTPUT);
  pinMode(VB1, OUTPUT);
  pinMode(VB2, OUTPUT);
  pinMode(VB3, OUTPUT);
  Serial.begin(115200);

  // Precompute the selected waveform into the 4-bit lookup table (0 to 15)
  for (int i = 0; i < SAMPLES; i++) {
    switch (WAVE_TYPE) {
      case WAVE_SINE: {
        float angle = (2.0 * PI * i) / SAMPLES;
        waveTable[i] = round(((sin(angle) + 1.0) / 2.0) * 15.0);
        break;
      }

      case WAVE_SQUARE: {
        // 50% duty cycle: first half HIGH (15), second half LOW (0)
        waveTable[i] = (i < SAMPLES / 2) ? 15 : 0;
        break;
      }

      case WAVE_SAWTOOTH: {
        // Linear ramp from 0 up to 15 across the cycle
        waveTable[i] = round(((float)i / (SAMPLES - 1)) * 15.0);
        break;
      }

      case WAVE_SINC: {
        // Normalized sinc(x) = sin(pi * x) / (pi * x) across [-3, +3] zero-crossings
        float x = ((float)i / (SAMPLES - 1)) * 6.0 - 3.0;
        float val;
        if (fabs(x) < 1e-5) {
          val = 1.0; // Avoid 0/0 division at the center peak (x = 0)
        } else {
          val = sin(PI * x) / (PI * x);
        }
        // Map sinc range [-0.217, 1.0] into [0, 15] so negative sidelobes aren't clipped
        float normalized = (val + 0.22) / 1.22;
        waveTable[i] = constrain(round(normalized * 15.0), 0, 15);
        break;
      }
    }
  }
}

void loop() {
  for (int i = 0; i < SAMPLES; i++) {
    int val = waveTable[i];

    // Write each bit of the 4-bit sample to the R-2R ladder pins
    digitalWrite(VB0, (val >> 0) & 1);
    digitalWrite(VB1, (val >> 1) & 1);
    digitalWrite(VB2, (val >> 2) & 1);
    digitalWrite(VB3, (val >> 3) & 1);

    // Controls wave frequency (~156 Hz at 100 us per sample with 64 samples)
    delayMicroseconds(100);
  }
}