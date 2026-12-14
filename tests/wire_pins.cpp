#include "InaBridge219.h"
#include <cassert>

FakeSerial Serial;
FakeWire Wire;

int main() {
  InaBridge219 sensor("INA219", 0x40);
  sensor.begin();
  assert(Wire.hz == 400000);
#if defined(ARDUINO_ARCH_ESP32)
  assert(Wire.sda == 8 && Wire.scl == 9 && Wire.explicitCalls == 1);
#else
  assert(Wire.sda == 4 && Wire.scl == 5 && Wire.defaultCalls == 1);
  // Respect a bus already assigned by the caller or another board variant.
  Wire.sda = 6;
  Wire.scl = 7;
  sensor.beginI2c();
  assert(Wire.sda == 6 && Wire.scl == 7);
#endif
  sensor.begin(12, 14, 100000);
  assert(Wire.hz == 100000);
#if defined(TEST_FIXED_WIRE)
  assert(Wire.explicitCalls == 0 && Wire.defaultCalls == 3);
#else
  assert(Wire.sda == 12 && Wire.scl == 14);
  sensor.begin(12);
  assert(Wire.sda == 12 && Wire.scl == 9);
#endif
}
