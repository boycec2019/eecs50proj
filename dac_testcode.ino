const int VB0 = 6; // LSB
const int VB1 = 5;
const int VB2 = 4;
const int VB3 = 3; // MSB
const int ADC_PIN = 0; // GPIO0 (ADC1_0)

void setup() {
  pinMode(VB0, OUTPUT);
  pinMode(VB1, OUTPUT);
  pinMode(VB2, OUTPUT);
  pinMode(VB3, OUTPUT);
  // Note: ADC pins do not need pinMode() when using analogRead()
  Serial.begin(115200);
}

void loop() {
  for (int val = 0; val < 16; val++) {
    // Set each bit of the 4-bit value
    digitalWrite(VB0, (val >> 0) & 1);
    digitalWrite(VB1, (val >> 1) & 1);
    digitalWrite(VB2, (val >> 2) & 1);
    digitalWrite(VB3, (val >> 3) & 1);

    delay(10); // Let voltage settle

    // Read calibrated millivolts directly from ESP32-C3 ADC
    uint32_t mv = analogReadMilliVolts(ADC_PIN);
    float expected_v = (val / 16.0) * 3.3;

    Serial.print("Step: ");
    Serial.print(val);
    Serial.print(" | Expected: ");
    Serial.print(expected_v, 2);
    Serial.print(" V | Measured: ");
    Serial.print(mv / 1000.0, 2);
    Serial.println(" V");

    delay(1000);
  }
}