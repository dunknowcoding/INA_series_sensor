/**
 * @file InaI2cBus.h
 * @brief Minimal I2C bus wrapper with bounded transactions.
 */
#pragma once

#include <Arduino.h>
#include <Wire.h>

#include "../InaWireCompat.h"
#include "InaTypes.h"

namespace Ina {

class I2cBus {
public:
  I2cBus() = default;

  /** Initialize Wire; pin args are honored on ESP32/RP2040, ignored on fixed-pin MCUs. */
  void begin(int sda, int scl, uint32_t hz) { InaWireBeginMapped(sda, scl, hz); }

  bool probe(uint8_t addr7) { return InaWireProbeAddr(addr7); }

  // Only publish a value after a complete transfer. A valid zero must not
  // be confused with a NACK, short response, or early stream exhaustion.
  Result readU16(uint8_t addr7, uint8_t reg, uint16_t& out) {
    uint8_t bytes[2];
    if (InaWireReadRegister(addr7, reg, bytes, sizeof(bytes)) != sizeof(bytes))
      return Result::Err(Status::BusError);
    out = static_cast<uint16_t>((static_cast<uint16_t>(bytes[0]) << 8) | bytes[1]);
    return Result::OK();
  }

  Result readU24Msb(uint8_t addr7, uint8_t reg, uint32_t& out) {
    uint8_t bytes[3];
    if (InaWireReadRegister(addr7, reg, bytes, sizeof(bytes)) != sizeof(bytes))
      return Result::Err(Status::BusError);
    out = (static_cast<uint32_t>(bytes[0]) << 16) |
          (static_cast<uint32_t>(bytes[1]) << 8) | bytes[2];
    return Result::OK();
  }

  Result readU40Msb(uint8_t addr7, uint8_t reg, uint64_t& out) {
    uint8_t bytes[5];
    if (InaWireReadRegister(addr7, reg, bytes, sizeof(bytes)) != sizeof(bytes))
      return Result::Err(Status::BusError);
    uint64_t value = 0;
    for (uint8_t byte : bytes) value = (value << 8) | byte;
    out = value;
    return Result::OK();
  }

  Result writeU16(uint8_t addr7, uint8_t reg, uint16_t val) {
    Wire.beginTransmission(addr7);
    const bool queued = Wire.write(reg) == 1 &&
                        Wire.write(static_cast<uint8_t>(val >> 8)) == 1 &&
                        Wire.write(static_cast<uint8_t>(val)) == 1;
    const int ec = Wire.endTransmission(true);
    return queued && ec == 0 ? Result::OK() : Result::Err(Status::BusError, (uint32_t)ec);
  }
};

}  // namespace Ina

