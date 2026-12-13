// Run from repository root:
// c++ -std=c++11 -Wall -Wextra -Werror -Itests/host -Isrc tests/ina_i2c_errors.cpp src/ina/Ina228Driver.cpp -o /tmp/ina-i2c-errors && /tmp/ina-i2c-errors
#include "../src/ina/Ina228Driver.h"
#include <cassert>

FakeWire Wire;
FakeSerial Serial;

int main() {
  Ina::I2cBus bus;
  Ina::Ina228Driver driver(bus, 0x40);
  uint16_t v16 = 13;
  uint32_t v24 = 14;
  uint64_t v40 = 15;

  Wire.txStatus = 2;
  assert(bus.readU16(0x40, 0, v16).status == Ina::Status::BusError && v16 == 13 && Wire.requestCount == 0);
  assert(driver.resetAccumulators().status == Ina::Status::BusError);
  assert(Wire.transactions.size() == 2 && Wire.transactions.back().size() == 1);

  Wire = FakeWire{};
  Wire.acceptWrite = false;
  assert(!bus.readU16(0x40, 0, v16).ok() && v16 == 13 && Wire.requestCount == 0);
  assert(Wire.transactions.size() == 1); // finish transaction even if no pointer could be queued

  Wire = FakeWire{};
  Wire.declaredLength = 2;
  Wire.received = {0x12, 0x34};
  assert(bus.readU16(0x40, 0, v16).ok() && v16 == 0x1234);
  assert(!bus.readU24Msb(0x40, 0, v24).ok() && v24 == 14);
  Wire.declaredLength = 5;
  assert(!driver.readEnergyRaw(v40).ok() && v40 == 15);
  Wire.received = {0, 0, 0, 0, 0};
  assert(driver.readEnergyRaw(v40).ok() && v40 == 0);
  Wire.received = {1, 2, 3, 4, 5};
  assert(driver.readEnergyRaw(v40).ok() && v40 == 0x0102030405ULL);
  Wire.declaredLength = 3;
  assert(bus.readU24Msb(0x40, 0, v24).ok() && v24 == 0x010203);

  Wire = FakeWire{};
  Wire.declaredLength = 2;
  Wire.received = {0, 0x10};
  assert(driver.resetAccumulators().ok());
  assert(Wire.transactions.size() == 2);
  assert((Wire.transactions.back() == std::vector<uint8_t>{0, 0x40, 0x10}));
}
