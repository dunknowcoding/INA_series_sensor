#pragma once
#include <stddef.h>
#include <stdint.h>
#include <cstdlib>
#include <string>
#include <strings.h>
#define F(value) value
constexpr int HEX = 16;
inline uint32_t millis() { return 0; }

struct String : std::string {
  using std::string::string;
  String substring(size_t pos) const { return String(substr(pos).c_str()); }
  int toInt() const { return std::atoi(c_str()); }
  float toFloat() const { return std::atof(c_str()); }
  bool equalsIgnoreCase(const char* other) const { return !strcasecmp(c_str(), other); }
  bool startsWith(const char* prefix) const { return find(prefix) == 0; }
  void replace(const char* from, const char* to) {
    const auto pos = find(from);
    if (pos != npos) std::string::replace(pos, std::string(from).size(), to);
  }
  void trim() {
    erase(0, find_first_not_of(" \t"));
    erase(find_last_not_of(" \t") + 1);
  }
};

struct FakeSerial {
  std::string input, output;
  void flush() {}
  int available() const { return input.size(); }
  int read() {
    if (input.empty()) return -1;
    int byte = input.front();
    input.erase(0, 1);
    return byte;
  }
  void print(const char* text) { output += text; }
  void print(char* text) { output += text; }
  void print(const String& text) { output += text; }
  void print(char c) { output += c; }
  void print(uint8_t value, int) {
    const char* digits = "0123456789ABCDEF";
    if (value > 15) print(digits[value >> 4]);
    print(digits[value & 15]);
  }
  void print(float value, int) { output += std::to_string(value); }
  template<class T> void print(T value) { output += std::to_string(value); }
  template<class T> void println(T value) { print(value); print('\n'); }
};
extern FakeSerial Serial;
