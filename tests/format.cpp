#include "../src/Ina16Format.h"
#include <cassert>
#include <cmath>
using namespace Ina16;

int main() {
  assert(config(Model::Dual) == 0x11 && config(Model::Quad) == 0x21);
  assert(shunt(Model::Dual) == 0 && bus(Model::Quad) == 1);
  assert(word(Model::PMBus, 0x34, 0x12) == 0x1234);
  assert(word(Model::Spi, 0x12, 0x34) == 0x1234);
  assert(command(0x3e, true) == 0xf9 && command(0x0e, false) == 0x38);
  assert(bus(Model::PMBus) == 0x88 && shunt(Model::PMBus) == 0xd1);
  assert(bus(Model::Spi) == 5 && shunt(Model::I2C) == 4);
  assert(std::fabs(volts(Model::PMBus, 4400) - 5.5f) < 1e-6f);
  assert(std::fabs(volts(Model::Quad, 30000) - 48.f) < 1e-5f);
  assert(std::fabs(volts(Model::Spi, 1760) - 5.5f) < 1e-6f);
  assert(std::fabs(differential(Model::Dual, 0, -400) + 0.001f) < 1e-8f);
  assert(std::fabs(differential(Model::Quad, 1, 1600) - 0.001f) < 1e-8f);
  assert(std::fabs(differential(Model::PMBus, 0, 400) - 0.001f) < 1e-8f);
  assert(std::fabs(differential(Model::Spi, 16, -800) + 0.001f) < 1e-8f);
  assert(std::fabs(differential(Model::I2C, 0, 200) - 0.001f) < 1e-8f);
}
