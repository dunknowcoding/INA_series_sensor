#include <math.h>
#include "InaBridgeCh1.h"
#include "InaJsonlProtocol.h"
#include "InaWireCompat.h"
#include <SPI.h>
#include <stdio.h>
#include <string.h>

using Ina16::Model;

static Model identify(const char* name) {
  if (!name) return Model::Invalid;
  if (!strcmp(name, "INA2227")) return Model::Dual;
  if (!strcmp(name, "INA4230") || !strcmp(name, "INA4235")) return Model::Quad;
  if (!strcmp(name, "INA233")) return Model::PMBus;
  if (!strcmp(name, "INA239") || !strcmp(name, "INA239-Q1")) return Model::Spi;
  if (!strcmp(name, "INA237") || !strcmp(name, "INA237-Q1") ||
      !strcmp(name, "INA238") || !strcmp(name, "INA238-Q1")) return Model::I2C;
  return Model::Invalid;
}

InaBridgeCh1::InaBridgeCh1(const char* chip, const char* msg, uint8_t address)
    : _chip(chip), _infoMsg(msg), _addr(address), _model(identify(chip)) {}

void InaBridgeCh1::begin(int sda, int scl, uint32_t hz) {
  _ready = false;
  if (_model == Model::Invalid) {
    Serial.println(F("{\"type\":\"ERR\",\"msg\":\"Unknown sensor\"}"));
    return;
  }
  if (_model == Model::Spi) {
    pinMode(_addr, OUTPUT);
    digitalWrite(_addr, HIGH);
    SPI.begin();
  } else {
    InaWireBeginMapped(sda, scl, hz);
  }
  uint16_t probe;
  if (_model == Model::I2C || _model == Model::Spi) {
    _ready = readWord(0x3e, probe) && probe == 0x5449;
  } else {
    _ready = readWord(Ina16::bus(_model), probe);
  }
  if (!_ready) {
    Serial.println(F("{\"type\":\"ERR\",\"msg\":\"Check sensor bus, address or CS\"}"));
    return;
  }
  // Preserve channel enables and conversion configuration.
  printInfo();
}

uint16_t InaBridgeCh1::transfer(uint8_t reg, bool read, uint16_t value) {
  SPI.beginTransaction(SPISettings(1000000, MSBFIRST, SPI_MODE1));
  digitalWrite(_addr, LOW);
  SPI.transfer(Ina16::command(reg, read));
  const uint8_t high = SPI.transfer(uint8_t(value >> 8));
  const uint8_t low = SPI.transfer(uint8_t(value));
  digitalWrite(_addr, HIGH);
  SPI.endTransaction();
  return Ina16::word(_model, high, low);
}

bool InaBridgeCh1::readWord(uint8_t reg, uint16_t& value) {
  if (_model == Model::Spi) {
    value = transfer(reg, true, 0);
    return true;
  }
  uint8_t data[2];
  if (_model == Model::PMBus) {
    Wire.beginTransmission(_addr);
    Wire.write(reg);
    if (Wire.endTransmission(false) || Wire.requestFrom((int)_addr, 2) != 2) return false;
    int a = Wire.read();
    int b = Wire.read();
    if (a < 0 || b < 0) return false;
    data[0] = a;
    data[1] = b;
  } else if (InaWireReadRegister(_addr, reg, data, 2) != 2) {
    return false;
  }
  value = Ina16::word(_model, data[0], data[1]);
  return true;
}

bool InaBridgeCh1::writeWord(uint8_t reg, uint16_t value) {
  if (_model == Model::Spi) {
    transfer(reg, false, value);
    uint16_t check;
    return readWord(reg, check) && (reg == 0x0b ? (check & 0xf000) == value : check == value);
  }
  Wire.beginTransmission(_addr);
  Wire.write(reg);
  Wire.write(uint8_t(_model == Model::PMBus ? value : value >> 8));
  Wire.write(uint8_t(_model == Model::PMBus ? value >> 8 : value));
  return Wire.endTransmission(true) == 0;
}

bool InaBridgeCh1::configureBusAlert5500mV() {
  if (!_ready || Ina16::multi(_model)) return false;
  if (_model == Model::PMBus) return writeWord(0x57, 4400); // default mask
  return writeWord(0x0e, 1760) && writeWord(0x0b, 0x8000);
}

bool InaBridgeCh1::readAndClearAlert(uint16_t& status) {
  if (!_ready || Ina16::multi(_model)) return false;
  if (_model != Model::PMBus) return readWord(0x0b, status);
  if (!readWord(0x79, status)) return false;
  Wire.beginTransmission(_addr);
  Wire.write(uint8_t(0x03)); // CLEAR_FAULTS, send byte
  return Wire.endTransmission(true) == 0;
}

float InaBridgeCh1::readDieTemperature() {
  uint16_t t;
  if (!_ready || (_model != Model::Spi && _model != Model::I2C) || !readWord(6, t)) return NAN;
  return int16_t(t) / 128.0f;
}

float InaBridgeCh1::readBusVoltage() {
  uint16_t raw;
  if (!_ready || !readWord(Ina16::bus(_model), raw)) return NAN;
  return Ina16::volts(_model, raw);
}

float InaBridgeCh1::readShuntVoltage() {
  uint16_t cfg = 0, raw;
  if (!_ready || (_model != Model::PMBus && !readWord(Ina16::config(_model), cfg)) ||
      !readWord(Ina16::shunt(_model), raw)) return NAN;
  return Ina16::differential(_model, cfg, int16_t(raw));
}

void InaBridgeCh1::printInfo() {
  char addrStr[8];
  snprintf(addrStr, sizeof(addrStr), "0x%02X", _addr);
  char buf[300];
  snprintf(buf, sizeof(buf),
           "{\"v\":1,\"type\":\"INFO\",\"msg\":\"%s No JSON samples until START (optional SR <Hz> first).\","
           "\"author\":\"NiusRobotLab\",\"chip\":\"%s\",\"addr\":\"%s\"}",
           _infoMsg, _chip, addrStr);
  Serial.println(buf);
}

// ── Standalone Measurement API ───────────────────────────────────

float InaBridgeCh1::readCurrent() {
  const float vsh = readShuntVoltage();
  const float r = (_rshuntOhm <= 0.0f) ? 0.1f : _rshuntOhm;
  return vsh / r;
}

float InaBridgeCh1::readPower() {
  const float vb = readBusVoltage();
  const float i  = readCurrent();
  return i * vb;
}

// ── Configuration API ────────────────────────────────────────────

void InaBridgeCh1::startStreaming() { _streaming = true; }
void InaBridgeCh1::stopStreaming()  { _streaming = false; }

void InaBridgeCh1::setSampleRate(int hz) {
  _sampleHz = InaJsonl::clampStreamRateI2c(hz);
}

void InaBridgeCh1::setRshunt(float ohm) {
  if (ohm <= 0.0f) ohm = 0.1f;
  _rshuntOhm = ohm;
}

// ── JSONL streaming (NiusRobotLab_INA_monitor compatible) ────────

void InaBridgeCh1::emitJsonSample() {
  const float vsh = readShuntVoltage();
  const float vb = readBusVoltage();
  if (!isfinite(vsh) || !isfinite(vb)) return;
  const float r = (_rshuntOhm <= 0.0f) ? 0.1f : _rshuntOhm;
  const float current_A = vsh / r;
  const float power_W = current_A * vb;
  const uint32_t t_ms = millis();
  char addrStr[8];
  snprintf(addrStr, sizeof(addrStr), "0x%02X", _addr);
  Serial.print(F("{\"v\":1,\"chip\":\""));
  Serial.print(_chip);
  Serial.print(F("\",\"addr\":\""));
  Serial.print(addrStr);
  Serial.print(F("\",\"seq\":")); Serial.print(_seq++);
  Serial.print(F(",\"t_ms\":")); Serial.print(t_ms);
  Serial.print(F(",\"bus_V\":")); Serial.print(vb, 6);
  Serial.print(F(",\"current_A\":")); Serial.print(current_A, 6);
  Serial.print(F(",\"power_W\":")); Serial.print(power_W, 6);
  Serial.println(F("}"));
}

// ── Serial command handling ──────────────────────────────────────

void InaBridgeCh1::handleCommand(const String& line) {
  String cmd = line;
  InaJsonl::normalizeCmd(cmd);
  if (cmd.length() == 0) return;
  if (cmd.equalsIgnoreCase("PING")) {
    InaJsonl::pong();
    return;
  }
  if (cmd.equalsIgnoreCase("START")) {
    _streaming = true;
    InaJsonl::ackStart();
    return;
  }
  if (cmd.equalsIgnoreCase("STOP")) {
    _streaming = false;
    InaJsonl::ackStop();
    return;
  }
  if (cmd.startsWith("SR ")) {
    _sampleHz = InaJsonl::clampStreamRateI2c(cmd.substring(3).toInt());
    InaJsonl::ackSr(_sampleHz);
    return;
  }
  if (cmd.startsWith("RSHUNT ")) {
    float rr = cmd.substring(7).toFloat();
    if (rr <= 0.0f) rr = 0.1f;
    _rshuntOhm = rr;
    InaJsonl::ackRshunt(_rshuntOhm);
    return;
  }
  InaJsonl::errUnknownCmd(cmd);
}

void InaBridgeCh1::tick() {
  String line;
  if (_rx.pollLine(line)) {
    handleCommand(line);
  }
  if (!_streaming) return;
  const uint32_t interval_ms = InaJsonl::sampleIntervalMs(_sampleHz);
  const uint32_t now = millis();
  if ((uint32_t)(now - _lastMs) >= interval_ms) {
    _lastMs = now;
    emitJsonSample();
  }
}
