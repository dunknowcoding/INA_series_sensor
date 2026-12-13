// INA237-Q1 | Connect SDA and SCL to board Wire pins. Check address straps.
// Set the actual shunt in ohms. Serial at 115200, send START for JSONL.
#include <INA_Series_Sensor.h>

static InaBridge16 sensor("INA237-Q1", "INA237-Q1 ready", 0x40);

void setup() {
  Serial.begin(115200);
  sensor.setRshunt(0.1f);
  sensor.begin(SDA, SCL);
}

void loop() {
  sensor.tick();
  // Estimate joules from power sampled once a second. No hardware accumulator.
  static uint32_t last;
  static float joules, previous;
  static bool valid;
  const uint32_t now = millis();
  const uint32_t elapsed = now - last;
  if (elapsed < 1000) return;
  last = now;
  const float watts = sensor.readPower();
  const float temp = sensor.readDieTemperature();
  if (!__builtin_isfinite(watts) || !__builtin_isfinite(temp)) { valid = false; return; }
  if (valid) joules += (watts + previous) * (elapsed * 0.0005f);
  previous = watts;
  valid = true;
  Serial.print(F("{\"type\":\"DIAG\",\"die_C\":"));
  Serial.print(temp, 3);
  Serial.print(F(",\"estimated_J\":"));
  Serial.print(joules, 6);
  Serial.println('}');
}
