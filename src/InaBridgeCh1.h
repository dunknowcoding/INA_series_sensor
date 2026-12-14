#pragma once

#include <Arduino.h>
#include <Wire.h>
#include "InaBoardCompat.h"
#include "InaSerialLineReader.h"

#include "Ina16Format.h"

// 16-bit bridge for INA2227/4230/4235 channel 1 and INA233/237/238/239.
// Pass the exact part name (including -Q1 where applicable) and address.
// For INA239 pass the SPI chip select pin in place of the I2C address.
// begin() preserves the conversion settings. Check ready() before use.
// Failed I2C reads return NAN and do not produce streaming samples.
class InaBridgeCh1 {
public:
  InaBridgeCh1(const char* chipJson, const char* infoMsg, uint8_t i2cAddr = 0x40);

  /**
   * @brief Initialize I2C bus, or SPI, probe the chip,
   *        and print an INFO line on Serial.
   * @param pinSda  SDA pin (supply both pins for explicit mapping on supported cores).
   * @param pinScl  SCL pin (supply both pins for explicit mapping on supported cores).
   * @param i2cHz   I2C clock frequency in Hz (default 400 kHz).
   */
  void begin(int pinSda = InaBoard::kDefaultSda, int pinScl = InaBoard::kDefaultScl, uint32_t i2cHz = 400000);

  /** @brief Legacy alias for begin(). */
  void beginI2c(int pinSda = InaBoard::kDefaultSda, int pinScl = InaBoard::kDefaultScl, uint32_t i2cHz = 400000) {
    begin(pinSda, pinScl, i2cHz);
  }

  /**
   * @brief Process serial commands and emit JSONL samples when streaming.
   *        Call once per loop() iteration.
   */
  void tick();
  bool ready() const { return _ready; }
  float readDieTemperature(); // INA237/238/239 only
  bool configureBusAlert5500mV(); // example threshold, single-channel only
  bool readAndClearAlert(uint16_t& status);

  // ── Standalone Measurement API (no Serial output) ───────────────

  /** @brief Read bus voltage in volts (V). */
  float readBusVoltage();

  /** @brief Read shunt voltage in volts (V). */
  float readShuntVoltage();

  /** @brief Read current in amperes (A). Uses software division: shuntV / Rshunt. */
  float readCurrent();

  /** @brief Read power in watts (W). Computed as current × busV. */
  float readPower();

  // ── Configuration ───────────────────────────────────────────────

  /** @brief Start JSONL streaming (equivalent to serial "START" command). */
  void startStreaming();

  /** @brief Stop JSONL streaming (equivalent to serial "STOP" command). */
  void stopStreaming();

  /** @brief Returns true if JSONL streaming is active. */
  bool isStreaming() const { return _streaming; }

  /** @brief Set JSONL streaming sample rate in Hz (clamped to 1–400). */
  void setSampleRate(int hz);

  /**
   * @brief Set shunt resistor value in ohms.
   * @param ohm  Shunt resistance (nonpositive values are clamped to 0.1 Ω).
   */
  void setRshunt(float ohm);

  /** @brief Get current shunt resistance in ohms. */
  float rshunt() const { return _rshuntOhm; }

  /** @brief Get I2C address or CS pin. */
  uint8_t address() const { return _addr; }

private:
  const char* _chip;
  const char* _infoMsg;
  uint8_t _addr;
  float _rshuntOhm = 0.1f;
  int _sampleHz = 10;
  bool _streaming = false;
  uint32_t _seq = 0;
  uint32_t _lastMs = 0;
  InaSerialLineReader _rx{96};

  Ina16::Model _model;
  bool _ready = false;
  bool readWord(uint8_t reg, uint16_t& value);
  bool writeWord(uint8_t reg, uint16_t value);
  uint16_t transfer(uint8_t reg, bool read, uint16_t value);
  void printInfo();
  void emitJsonSample();
  void handleCommand(const String& line);
};

using InaBridge16 = InaBridgeCh1;
