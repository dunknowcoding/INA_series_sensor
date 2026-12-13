// INA238-Q1 | Connect SDA and SCL to board Wire pins. Check address straps.
// Set the actual shunt in ohms. Serial at 115200, send START for JSONL.
#include <INA_Series_Sensor.h>

static InaBridge16 sensor("INA238-Q1", "INA238-Q1 ready", 0x40);

void setup() {
  Serial.begin(115200);
  sensor.setRshunt(0.1f);
  sensor.begin(SDA, SCL);
}

void loop() {
  sensor.tick();
}
