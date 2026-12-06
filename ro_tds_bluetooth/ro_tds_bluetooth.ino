// Two analog TDS sensors + HC-05 / HC-06 Bluetooth module on an Arduino Uno/Nano (5V).
// Sends one line about every second to BOTH Bluetooth and USB:  inlet,outlet   e.g.  680,22
//
// Wiring:
//   HC-05 TXD  -> Arduino pin 2
//   HC-05 RXD  -> Arduino pin 3  (through a voltage divider: pin 3 -> 1k ohm -> RXD, and RXD -> 2k ohm -> GND)
//   HC-05 VCC  -> 5V       HC-05 GND -> GND
//   Inlet TDS sensor signal  -> A0     Outlet TDS sensor signal -> A1

#include <SoftwareSerial.h>

SoftwareSerial bt(2, 3);   // RX, TX  (Arduino side)

const int INLET_PIN  = A0;   // sensor BEFORE the RO membrane
const int OUTLET_PIN = A1;   // sensor AFTER the RO membrane
const float VREF = 5.0;
const float WATER_TEMP_C = 25.0;

// Calibration multipliers: leave at 1.0 first, then adjust
const float INLET_CAL  = 1.0;
const float OUTLET_CAL = 1.0;

float readTDS(int pin, float cal) {
  long sum = 0;
  const int N = 30;
  for (int i = 0; i < N; i++) { sum += analogRead(pin); delay(10); }
  float voltage = (sum / (float)N) * VREF / 1024.0;
  float comp = 1.0 + 0.02 * (WATER_TEMP_C - 25.0);
  float v = voltage / comp;
  float tds = (133.42 * v * v * v - 255.86 * v * v + 857.39 * v) * 0.5;
  tds *= cal;
  return tds < 0 ? 0 : tds;
}

void setup() {
  Serial.begin(9600);   // USB (for the Serial Monitor)
  bt.begin(9600);       // Bluetooth module (HC-05 / HC-06 default speed)
}

void loop() {
  float inlet  = readTDS(INLET_PIN,  INLET_CAL);
  float outlet = readTDS(OUTLET_PIN, OUTLET_CAL);

  Serial.print(inlet, 0);  Serial.print(",");  Serial.println(outlet, 0);
  bt.print(inlet, 0);      bt.print(",");      bt.println(outlet, 0);

  delay(700);
}
