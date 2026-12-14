#pragma once
#include "Arduino.h"
#include <vector>

struct FakeWire {
  bool acceptWrite = true;
  size_t writeCapacity = 32;
  uint8_t txStatus = 0;
  int declaredLength = 0, requestCount = 0;
  size_t readIndex = 0;
  std::vector<uint8_t> received, sent;
  std::vector<std::vector<uint8_t>> transactions;

  int sda = 4, scl = 5, defaultCalls = 0, explicitCalls = 0;
  uint32_t hz = 0;
  void begin() { ++defaultCalls; }
#if !defined(TEST_FIXED_WIRE)
  void begin(uint8_t data, uint8_t clock) {
    sda = data;
    scl = clock;
    ++explicitCalls;
  }
#endif
  void setTimeOut(unsigned) {}
  void setClock(uint32_t value) { hz = value; }
  void beginTransmission(uint8_t) { sent.clear(); }
  size_t write(uint8_t byte) {
    if (!acceptWrite || sent.size() >= writeCapacity) return 0;
    sent.push_back(byte);
    return 1;
  }
  uint8_t endTransmission(bool = true) {
    transactions.push_back(sent);
    return txStatus;
  }
  size_t requestFrom(int, int) {
    ++requestCount;
    readIndex = 0;
    return static_cast<size_t>(declaredLength);
  }
  int read() { return readIndex < received.size() ? received[readIndex++] : -1; }
};
extern FakeWire Wire;
