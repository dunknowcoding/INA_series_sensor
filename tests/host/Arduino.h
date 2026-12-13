#pragma once
#include <stddef.h>
#include <stdint.h>
#define F(value) value
struct FakeSerial {
  void println(const char*) {}
};
extern FakeSerial Serial;
