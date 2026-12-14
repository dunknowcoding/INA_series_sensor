#!/usr/bin/env bash
set -eu
cd "$(dirname "$0")/.."
out=$(mktemp)
trap 'rm -f "$out"' EXIT
check() {
  "${CXX:-c++}" -std=c++11 -Wall -Wextra -Werror -Itests/host -Isrc "$@" -o "$out"
  "$out"
  echo "PASS $1"
}
check tests/format.cpp
check tests/ina_i2c_errors.cpp src/ina/Ina228Driver.cpp
check tests/alert_guards.cpp src/ina/Ina{219,226,228,3221}Driver.cpp
check tests/bridge219.cpp src/InaBridge219.cpp
check tests/wire_pins.cpp -DARDUINO_ARCH_NRF52 src/InaBridge219.cpp
check tests/wire_pins.cpp -DARDUINO_ARCH_ESP32 src/InaBridge219.cpp
check tests/wire_pins.cpp -DARDUINO_NANO33BLE -DTEST_FIXED_WIRE src/InaBridge219.cpp
