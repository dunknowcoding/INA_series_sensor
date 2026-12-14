// INA220-Q1 software threshold example. The historical folder name is retained
// for existing links. This chip has no ALERT pin. Do not wire an interrupt.
// Confirm the board's I2C address and SDA/SCL mapping before use.
// Polling can miss short excursions and is only a measurement example.
#include <INA_Series_Sensor.h>

static InaBridge219 sensor("INA220-Q1", 0x40);
static Ina::I2cBus bus;
static const float thresholdV = 5.5f;

void setup() {
  Serial.begin(115200);
  sensor.begin();  // Nordic uses the board Wire pins. ESP32 keeps GPIO 8/9.
}

void loop() {
  sensor.tick();
  static uint32_t previous = 0;
  static bool above = false;
  const uint32_t now = millis();
  if (now - previous < 100) return;
  previous = now;

  uint16_t raw;
  if (!bus.readU16(0x40, 0x02, raw).ok()) return;
  const float volts = (raw >> 3) * 0.004f;
  if (volts > thresholdV && !above) {
    Serial.print(F("{\"v\":1,\"type\":\"ALERT_EVENT\",\"source\":\"poll\",\"bus_V\":"));
    Serial.print(volts, 3);
    Serial.println('}');
  }
  above = volts > thresholdV;
}
