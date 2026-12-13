// INA239-Q1 | SPI mode 1. Use board SCK, MOSI, MISO and SS (CS).
// Set the actual shunt in ohms. Serial at 115200, send START for JSONL.
#include <INA_Series_Sensor.h>

static InaBridge16 sensor("INA239-Q1", "INA239-Q1 ready", SS);

void setup() {
  Serial.begin(115200);
  sensor.setRshunt(0.1f);
  sensor.begin();
}

void loop() {
  sensor.tick();
}
