// c++ -std=c++11 -Wall -Wextra -Werror -Itests/host -Isrc tests/bridge219.cpp src/InaBridge219.cpp -o /tmp/bridge && /tmp/bridge
#include "../src/InaBridge219.h"
#include <cassert>
FakeSerial Serial;
FakeWire Wire;

int main() {
  InaBridge219 sensor("INA220-Q1", 0x40);
  Serial.input = "ALERT BOV 5.5\r\nALERT OFF\nDIAG\nPING\n";
  sensor.tick();
  sensor.tick();
  assert(Wire.transactions.empty());
  assert(Serial.output.find("ACK") == std::string::npos);
  assert(Serial.output.find("Unsupported") != std::string::npos);
  Wire.declaredLength = 2;
  Wire.received = {0x12, 0x34};
  sensor.tick();
  assert((Wire.transactions == std::vector<std::vector<uint8_t>>{{0}, {5}}));
  assert(Serial.output.find("\"addr\":\"0x40\",\"config\":4660,\"calibration\":4660,\"alert_supported\":false") != std::string::npos);
  sensor.tick();
  assert(Serial.output.find("PONG") != std::string::npos);
}
