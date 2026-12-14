/**
 * @file InaBoardCompat.h
 * @brief Nordic nRF52 / nRF53 and related board-package detection for portable I2C/SPI setup.
 */
#pragma once

#include <Arduino.h>

// Nordic cores vary. Only call the two-pin overload when provided.
#if defined(ARDUINO_ARCH_ESP32) || defined(ARDUINO_ARCH_NRF52) || defined(ARDUINO_ARCH_NRF52840) \
    || defined(ARDUINO_ARCH_NRF53) || defined(ARDUINO_NRF52_ADAFRUIT_FEATHER) \
    || defined(ARDUINO_NANO33BLE)
#define INA_WIRE_SUPPORTS_PIN_REMAP 1
#else
#define INA_WIRE_SUPPORTS_PIN_REMAP 0
#endif

#if defined(ARDUINO_ARCH_NRF53) || defined(NRF5340_XXAA) || defined(NRF5340_XXAA_APPLICATION) \
    || defined(ARDUINO_NRF5340_XXAA)
#define INA_BOARD_IS_NRF53 1
#else
#define INA_BOARD_IS_NRF53 0
#endif

#if defined(ARDUINO_ARCH_NRF52) || defined(ARDUINO_ARCH_NRF52840) \
    || defined(ARDUINO_NRF52_ADAFRUIT_FEATHER) || defined(ARDUINO_NANO33BLE) \
    || defined(NRF52840_XXAA)
#define INA_BOARD_IS_NRF52 1
#else
#define INA_BOARD_IS_NRF52 0
#endif

inline bool InaBoardIsNrf() {
#if INA_BOARD_IS_NRF52 || INA_BOARD_IS_NRF53
  return true;
#else
  return false;
#endif
}

// The no-argument Nordic path must leave the BSP's Wire mapping intact.
// Retain the original ESP32-C3 pins on ESP32. Fixed-pin cores ignore both.
namespace InaBoard {
#if INA_BOARD_IS_NRF52 || INA_BOARD_IS_NRF53
static constexpr int kDefaultSda = -1;
#else
static constexpr int kDefaultSda = 8;
#endif
// Preserve the old begin(sda) overload. With no SDA the pair is ignored.
static constexpr int kDefaultScl = 9;
}  // namespace InaBoard
