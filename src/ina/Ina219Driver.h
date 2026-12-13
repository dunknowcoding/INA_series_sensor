/**
 * @file Ina219Driver.h
 * @brief Legacy alert API. INA219 and INA220 have no hardware ALERT output.
 */
#pragma once

#include <Arduino.h>

#include "InaI2cBus.h"
#include "InaTypes.h"

namespace Ina {

class Ina219Driver {
public:
  explicit Ina219Driver(I2cBus& bus, uint8_t addr7 = 0x40) : _bus(bus), _addr(addr7) {}

  uint8_t address() const { return _addr; }
  void setAddress(uint8_t addr7) { _addr = addr7; }

  // All alert operations return Status::Unsupported without bus traffic.
  Result alertDisable();
  Result alertEnableConversionReady(const AlertConfig& cfg = {});
  Result alertEnableBusOverVoltage_V(float limit_V, const AlertConfig& cfg = {});
  Result alertEnableBusUnderVoltage_V(float limit_V, const AlertConfig& cfg = {});
  Result alertEnableShuntOverVoltage_uV(float limit_uV, const AlertConfig& cfg = {});

  Result alertReadStatus(AlertStatus& out);

  // -------- Pro API --------
  Result readMaskEnable(uint16_t& out);
  Result writeMaskEnable(uint16_t v);
  Result readAlertLimit(uint16_t& out);
  Result writeAlertLimit(uint16_t v);
  Result setAlertLatch(bool enable);
  Result setAlertPolarityActiveHigh(bool enable);

  // Legacy numeric conversions only. These parts have no alert limit register.
  static uint16_t busVoltageToAlertLimitRaw(float limit_V);
  static uint16_t shuntVoltageToAlertLimitRaw_uV(float limit_uV);

private:
  I2cBus& _bus;
  uint8_t _addr;
};

}  // namespace Ina
