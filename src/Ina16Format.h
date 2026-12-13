#pragma once
#include <stdint.h>

namespace Ina16 {
enum class Model { Dual, Quad, PMBus, I2C, Spi, Invalid };
inline bool multi(Model m) { return m == Model::Dual || m == Model::Quad; }
inline uint8_t config(Model m) { return m == Model::Dual ? 0x11 : m == Model::Quad ? 0x21 : 0; }
inline uint8_t shunt(Model m) { return multi(m) ? 0 : m == Model::PMBus ? 0xd1 : 4; }
inline uint8_t bus(Model m) { return multi(m) ? 1 : m == Model::PMBus ? 0x88 : 5; }
inline uint8_t command(uint8_t reg, bool read) { return (reg << 2) | (read ? 1 : 0); }
inline uint16_t word(Model m, uint8_t a, uint8_t b) {
  return m == Model::PMBus ? (uint16_t(b) << 8) | a : (uint16_t(a) << 8) | b;
}
inline float volts(Model m, uint16_t raw) {
  return raw * (multi(m) ? 0.0016f : m == Model::PMBus ? 0.00125f : 0.003125f);
}
inline float differential(Model m, uint16_t cfg, int16_t raw) {
  if (multi(m)) return raw * ((cfg & 1) ? 0.625e-6f : 2.5e-6f);
  if (m == Model::PMBus) return raw * 2.5e-6f;
  return raw * ((cfg & 16) ? 1.25e-6f : 5e-6f);
}
}
