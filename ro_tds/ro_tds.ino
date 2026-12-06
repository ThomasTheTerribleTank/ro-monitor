// Two analog TDS sensors (e.g. DFRobot Gravity TDS) on an Arduino Uno/Nano (5V).
// Prints one line per second:  inlet,outlet   (in ppm), e.g.  680,22

const int INLET_PIN  = A0;   // sensor BEFORE the RO membrane
const int OUTLET_PIN = A1;   // sensor AFTER the RO membrane
const float VREF = 5.0;      // 5.0 for Uno/Nano, 3.3 for 3.3V boards
const float WATER_TEMP_C = 25.0;  // change if you add a temperature sensor

// Calibration multipliers: leave at 1.0 first, then adjust
// (reading a known solution, e.g. 342 ppm: factor = 342 / what you see)
const float INLET_CAL  = 1.0;
const float OUTLET_CAL = 1.0;

float readTDS(int pin, float cal) {
  long sum = 0;
  const int N = 30;
  for (int i = 0; i < N; i++) { sum += analogRead(pin); delay(10); }
  float voltage = (sum / (float)N) * VREF / 1024.0;
  float comp = 1.0 + 0.02 * (WATER_TEMP_C - 25.0);   // temperature compensation
  float v = voltage / comp;
  float tds = (133.42 * v * v * v - 255.86 * v * v + 857.39 * v) * 0.5;
  tds *= cal;
  return tds < 0 ? 0 : tds;
}

void setup() {
  Serial.begin(9600);
}

void loop() {
  float inlet  = readTDS(INLET_PIN,  INLET_CAL);
  float outlet = readTDS(OUTLET_PIN, OUTLET_CAL);
  Serial.print(inlet, 0);
  Serial.print(",");
  Serial.println(outlet, 0);
  delay(700);   // about one reading per second in total
}
