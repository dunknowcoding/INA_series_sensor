// c++ -std=c++11 -Wall -Wextra -Werror -Itests/host -Isrc tests/alert_guards.cpp src/ina/Ina{219,226,228,3221}Driver.cpp -o /tmp/alerts && /tmp/alerts
#include "../src/ina/Ina219Driver.h"
#include "../src/ina/Ina226Driver.h"
#include "../src/ina/Ina228Driver.h"
#include "../src/ina/Ina3221Driver.h"
#include <cassert>
FakeWire Wire;
FakeSerial Serial;

int main() {
  Ina::I2cBus bus;
  Ina::Ina219Driver legacy(bus);
  uint16_t value = 7;
  Ina::AlertStatus status;
  status.asserted = true;
  using Ina::Status;
  assert(legacy.alertEnableBusOverVoltage_V(5).status == Status::Unsupported);
  assert(legacy.readMaskEnable(value).status == Status::Unsupported && value == 7);
  assert(legacy.writeAlertLimit(3).status == Status::Unsupported);
  assert(legacy.alertReadStatus(status).status == Status::Unsupported && status.asserted);
  assert(legacy.alertDisable().status == Status::Unsupported);
  assert(Wire.transactions.empty());

  Ina::Ina226Driver single(bus);
  Ina::Ina228Driver precision(bus);
  Ina::Ina3221Driver triple(bus);
  // Pointer writes succeed but the requested register data is missing.
  assert(single.setAlertLatch(true).status == Status::BusError);
  assert(single.setAlertPolarityActiveHigh(true).status == Status::BusError);
  assert(precision.setAlertLatch(true).status == Status::BusError);
  assert(precision.setAlertPolarityActiveHigh(true).status == Status::BusError);
  assert(precision.alertEnableConversionReady().status == Status::BusError);
  assert(Wire.transactions.size() == 5);
  for (const auto& tx : Wire.transactions) assert(tx.size() == 1);

  Wire = FakeWire{};
  assert(triple.enableWarningOverCurrent_A(1, 1, .01f).status == Status::BusError);
  assert(triple.enableCriticalOverCurrent_A(1, 1, .01f).status == Status::BusError);
  assert(triple.enableSummationAlert_uV(100).status == Status::BusError);
  assert(Wire.transactions.size() == 6);
  for (size_t i = 1; i < 6; i += 2) assert(Wire.transactions[i].size() == 1);

  Wire = FakeWire{};
  Wire.declaredLength = 2;
  Wire.received = {0x20, 1};
  assert(precision.setAlertLatch(true).ok());
  assert((Wire.transactions.back() == std::vector<uint8_t>{0x0b, 0xa0, 1}));
  Wire.acceptWrite = false;
  assert(bus.writeU16(0x40, 1, 2).status == Status::BusError);
  assert(Wire.transactions.back().empty());
  for (size_t capacity : {1u, 2u}) {
    Wire = FakeWire{};
    Wire.writeCapacity = capacity;
    assert(bus.writeU16(0x40, 1, 0x1234).status == Status::BusError);
    assert(Wire.transactions.size() == 1 && Wire.transactions[0].size() == capacity);
  }
}
