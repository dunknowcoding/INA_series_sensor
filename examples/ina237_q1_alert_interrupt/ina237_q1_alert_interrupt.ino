// INA237-Q1 | Connect SDA and SCL to board Wire pins. Check address straps.
// Set the actual shunt in ohms. Serial at 115200, send START for JSONL.
#include <INA_Series_Sensor.h>

static InaBridge16 sensor("INA237-Q1", "INA237-Q1 ready", 0x40);

// Active-low ALERT with external pull-up to the MCU logic rail.
// Choose an interrupt-capable pin different from the bus pins.
constexpr int alertPin = 2;
volatile bool pending = false;
void onAlert() { pending = true; }

void setup() {
  Serial.begin(115200);
  sensor.setRshunt(0.1f);
  sensor.begin(SDA, SCL);
  pinMode(alertPin, INPUT);
  attachInterrupt(digitalPinToInterrupt(alertPin), onAlert, FALLING);
  if (!sensor.configureBusAlert5500mV()) {
    Serial.println(F("{\"type\":\"ERR\",\"msg\":\"Alert configuration failed\"}"));
  }
  if (!digitalRead(alertPin)) pending = true;
}

void loop() {
  sensor.tick();
  if (pending) {
    pending = false;
    uint16_t status;
    if (sensor.readAndClearAlert(status)) {
      Serial.print(F("{\"type\":\"ALERT_EVENT\",\"status\":"));
      Serial.print(status);
      Serial.println('}');
    } else {
      Serial.println(F("{\"type\":\"ERR\",\"msg\":\"Status read or clear failed\"}"));
    }
  }
}
