/**
 * @file Ina219Driver.cpp
 */
#include "Ina219Driver.h"
#include "InaMathCompat.h"

namespace Ina {

// The INA219 and INA220 register maps end at Calibration (05h).
// Keep existing sketches source compatible without touching reserved addresses.
Result Ina219Driver::readMaskEnable(uint16_t&) {
  return Result::Err(Status::Unsupported);
}

Result Ina219Driver::writeMaskEnable(uint16_t) {
  return Result::Err(Status::Unsupported);
}

Result Ina219Driver::readAlertLimit(uint16_t&) {
  return Result::Err(Status::Unsupported);
}

Result Ina219Driver::writeAlertLimit(uint16_t) {
  return Result::Err(Status::Unsupported);
}

Result Ina219Driver::setAlertLatch(bool) {
  return Result::Err(Status::Unsupported);
}

Result Ina219Driver::setAlertPolarityActiveHigh(bool) {
  return Result::Err(Status::Unsupported);
}

Result Ina219Driver::alertDisable() {
  return Result::Err(Status::Unsupported);
}

Result Ina219Driver::alertEnableConversionReady(const AlertConfig&) {
  return Result::Err(Status::Unsupported);
}

Result Ina219Driver::alertEnableBusOverVoltage_V(float, const AlertConfig&) {
  return Result::Err(Status::Unsupported);
}

Result Ina219Driver::alertEnableBusUnderVoltage_V(float, const AlertConfig&) {
  return Result::Err(Status::Unsupported);
}

Result Ina219Driver::alertEnableShuntOverVoltage_uV(float, const AlertConfig&) {
  return Result::Err(Status::Unsupported);
}

Result Ina219Driver::alertReadStatus(AlertStatus&) {
  return Result::Err(Status::Unsupported);
}

uint16_t Ina219Driver::busVoltageToAlertLimitRaw(float limit_V) {
  if (!isfinite(limit_V) || limit_V < 0) limit_V = 0;
  const uint32_t mv = (uint32_t)(limit_V * 1000.0f + 0.5f);
  const uint32_t steps = mv / 4u;
  const uint32_t reg = (steps & 0x1FFFu) << 3;
  return (uint16_t)(reg > 0xFFFFu ? 0xFFFFu : reg);
}

uint16_t Ina219Driver::shuntVoltageToAlertLimitRaw_uV(float limit_uV) {
  if (!isfinite(limit_uV)) limit_uV = 0;
  const float abs_uV = fabsf(limit_uV);
  const uint32_t raw = (uint32_t)(abs_uV / 10.0f + 0.5f);
  return (uint16_t)(raw > 0x7FFFu ? 0x7FFFu : raw);
}

}  // namespace Ina
