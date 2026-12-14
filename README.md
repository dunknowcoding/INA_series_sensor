<p align="center">
  <img src="docs/banner.svg" alt="INA Series Sensor" width="720">
</p>

<h1 align="center">INA Series Sensor</h1>

<p align="center">
  <strong>All-in-one Arduino library for Texas Instruments INA-series current / voltage / power monitors</strong>
</p>

<p align="center">
  <a href="#supported-chips">26 chips</a> ·
  <a href="#features">Two modes</a> ·
  <a href="docs/API_EN.md">API Reference</a> · <a href="docs/API_CHN.md">API 参考手册</a> ·
  <a href="docs/USAGE_EN.md">User Guide</a> · <a href="docs/USAGE_CHN.md">使用指南</a> ·
  <a href="https://github.com/dunknowcoding/NiusRobotLab_INA_monitor">INA Monitor Tool</a>
</p>

---

**INA219 / INA220 correction** — Do not wire IC pin 3 as ALERT. These devices
have no ALERT pin. Historical alert examples now poll bus voltage. See the
[package and register references](docs/USAGE_EN.md).
For a different part, verify the marking and exact board schematic first.

## Features

| | |
|---|---|
| **Broad chip coverage** | INA219, INA220, INA226, INA228, INA229 (SPI), INA230–239, INA740X, INA3221, INA2227, INA4230, INA4235 — including Q1 automotive variants |
| **Two usage modes** | **JSONL streaming** for the [NiusRobotLab_INA_monitor](https://github.com/dunknowcoding/NiusRobotLab_INA_monitor) desktop tool, **or** standalone direct-read API for your own code — both can be combined |
| **Multi-platform** | Arduino AVR, ESP32 / ESP8266, RP2040 / RP2350, SAMD, STM32, megaAVR, Renesas, ArduinoNRF nRF52, Adafruit / Mbed Nordic nRF52/nRF53 — `architectures=*` |
| **Per-channel control** | INA3221 triple-channel: independent shunt resistor, enable/disable, per-channel reading |
| **Advanced sensing** | INA228/229: die temperature, energy accumulation, charge accumulation |
| **69 examples** | Basic measurements, temperature and energy readings, software thresholds and hardware alerts where supported |

## Quick Start

### Install

**Arduino IDE:** Sketch → Include Library → Add .ZIP Library → select the downloaded `.zip`.

**PlatformIO:** Add to `platformio.ini`:
```ini
lib_deps = dunknowcoding/INA Series Sensor
```

### Mode A — JSONL Streaming (with INA Monitor)

```cpp
#include <INA_Series_Sensor.h>

static InaBridge228 sensor("INA228", 0x40);

void setup() {
  Serial.begin(115200);
  sensor.begin();  // Board Wire pins on Nordic, GPIO 8/9 on ESP32
}

void loop() {
  sensor.tick();  // Responds to START/STOP/SR commands from INA Monitor
}
```

Open [NiusRobotLab_INA_monitor](https://github.com/dunknowcoding/NiusRobotLab_INA_monitor), connect the serial port, and click **Start** to see real-time voltage / current / power graphs.

### Mode B — Standalone Direct Reading

```cpp
#include <INA_Series_Sensor.h>

static InaBridge228 sensor("INA228", 0x40);

void setup() {
  Serial.begin(115200);
  sensor.begin(8, 9);
  sensor.setRshunt(0.1);  // 100 mΩ shunt
  sensor.setImax(10.0);   // 10 A max
}

void loop() {
  if (sensor.dataReady()) {
    float voltage = sensor.readBusVoltage();  // V
    float current = sensor.readCurrent();     // A
    float power   = sensor.readPower();       // W
    float temp    = sensor.readDieTemp();     // °C (INA228 only)

    Serial.print("V="); Serial.print(voltage, 3);
    Serial.print(" I="); Serial.print(current, 4);
    Serial.print(" P="); Serial.print(power, 4);
    Serial.print(" T="); Serial.println(temp, 1);
  }
  delay(100);
}
```

### INA3221 — Multi-Channel

```cpp
static InaBridge3221 sensor("INA3221", 0x40);

void setup() {
  Serial.begin(115200);
  sensor.begin(8, 9);
  sensor.setRshunt(1, 0.100);  // CH1: 100 mΩ
  sensor.setRshunt(2, 0.050);  // CH2:  50 mΩ
  sensor.setRshunt(3, 0.010);  // CH3:  10 mΩ
}

void loop() {
  if (sensor.dataReady()) {
    for (uint8_t ch = 1; ch <= 3; ch++) {
      Serial.print("CH"); Serial.print(ch);
      Serial.print(": ");
      Serial.print(sensor.readBusVoltage(ch), 3);
      Serial.print("V  ");
      Serial.print(sensor.readCurrent(ch), 4);
      Serial.println("A");
    }
    Serial.println();
  }
  delay(500);
}
```

## Supported Chips

| Bridge Class | Chips | Interface | Channels | Special Features |
|---|---|---|---|---|
| `InaBridge219` | INA219, INA220, INA220-Q1 | I²C | 1 | Polling only, no ALERT pin |
| `InaBridge226` | INA226, INA226-Q1, INA230–232, INA234, INA236 | I²C | 1 | — |
| `InaBridge228` | INA228, INA228-Q1, INA740X | I²C | 1 | Die temp, energy, charge |
| `InaBridge229Spi` | INA229, INA229-Q1 | SPI | 1 | Die temp, energy, charge |
| `InaBridge3221` | INA3221, INA3221-Q1 | I²C | 3 | Per-channel control |
| `InaBridgeCh1` | INA2227, INA4230, INA4235 | I²C | 1 (CH1) | — |
| `InaBridge16` | INA233 | PMBus via Wire | 1 | Little-endian Read Word, no PEC |
| `InaBridge16` | INA237/238 (+ Q1) | I²C | 1 | Temperature, software power |
| `InaBridge16` | INA239 (+ Q1) | SPI | 1 | CS in place of address |

## Tested Platforms

| Platform | Status | Notes |
|---|---|---|
| Arduino AVR (Uno, Mega, Nano) | ✅ Verified | Primary test target |
| ESP32 / ESP32-S3 / ESP32-C3 | ✅ Verified | Recommended — GPIO remapping via `begin(SDA, SCL)` |
| ESP8266 | ✅ Compatible | `IRAM_ATTR` for ISR supported |
| RP2040 (Raspberry Pi Pico) | ✅ Compatible | — |
| SAMD (Arduino Zero, MKR) | ✅ Compatible | — |
| STM32 (Nucleo) | ✅ Compatible | — |
| megaAVR (Nano Every) | ✅ Compatible | — |
| Renesas RA (UNO R4) | ✅ Compatible | — |
| ArduinoNRF nRF52 (ProMicro, SuperMini, XIAO, …) | ✅ Verified (compile) | `begin(SDA, SCL)` pin remap; 3.3 V I2C |
| Adafruit nRF52 / Mbed Nano 33 BLE | ✅ Compatible | Feather, Nano 33 BLE; default `Wire` pins when remap unsupported |
| Nordic nRF5340 (application core) | ✅ Compatible (compile) | Same I2C API; verify pins on your board package |

## Documentation

| Document | Description |
|---|---|
| **[API Reference (EN)](docs/API_EN.md)** | Complete API for all Bridge classes — parameters, return values, usage examples |
| **[API 参考手册 (中文)](docs/API_CHN.md)** | 完整 API 参考 — 参数、返回值、使用示例 |
| **[User Guide (EN)](docs/USAGE_EN.md)** | Wiring diagrams, commercial module compatibility, INA Monitor setup, standalone usage |
| **[使用指南 (中文)](docs/USAGE_CHN.md)** | 接线说明、商用模块兼容性、INA Monitor 设置、独立使用指南 |

## Project Structure

```
INA_series_sensor/
├── src/
│   ├── INA_Series_Sensor.h          # Main include — pulls in everything
│   ├── InaBridge219.h/.cpp          # INA219/220 bridge
│   ├── InaBridge226.h/.cpp          # INA226 family bridge
│   ├── InaBridge228.h/.cpp          # INA228 digital family bridge
│   ├── InaBridge229Spi.h/.cpp       # INA229 SPI bridge
│   ├── InaBridge3221.h/.cpp         # INA3221 triple-channel bridge
│   ├── InaBridgeCh1.h/.cpp          # INA2227/4230/4235 CH1-only bridge
│   ├── InaBridgeUnknown.h/.cpp      # Placeholder (no sensor)
│   ├── InaJsonlProtocol.h           # JSONL serial protocol helpers
│   ├── InaSerialLineReader.h        # Non-blocking serial line reader
│   ├── InaWireCompat.h              # Portable I²C helpers
│   ├── InaBoardCompat.h             # Nordic nRF52/nRF53 board detection
│   ├── InaMathCompat.h              # Safe <math.h> on min/max macro cores
│   ├── InaSpiCompat.h               # SPI pin mapping helpers
│   └── ina/                         # Low-level driver layer
│       ├── Ina219Driver.h/.cpp      # INA219 legacy API (no ALERT)
│       ├── Ina226Driver.h/.cpp      # INA226 alert driver
│       ├── Ina228Driver.h/.cpp      # INA228 temp/energy/alert driver
│       ├── Ina229Driver.h/.cpp      # INA229 SPI driver
│       ├── Ina3221Driver.h/.cpp     # INA3221 alert driver
│       └── ...
├── examples/                        # 69 ready-to-flash examples
└── docs/
    ├── API_EN.md                    # API reference (English)
    ├── API_CHN.md                   # API 参考手册 (中文)
    ├── USAGE_EN.md                  # User guide (English)
    └── USAGE_CHN.md                 # 使用指南 (中文)
```

## License

MIT — see [LICENSE](LICENSE) for details.

## Author

**NiusRobotLab / dunknowcoding** — [GitHub](https://github.com/dunknowcoding)

### Checking the 16-bit measurement path

Use the exact part marking, including the suffix, when constructing
`InaBridge16`. Check the resistance printed on the installed shunt and call
`setRshunt()` in ohms. Do not assume every board uses 0.1 Ω. Use the MCU
logic rail for pull-ups. Change SS or the alert GPIO if the board shares it
with another peripheral. On SPI the JSON address field denotes CS.

* [INA233](https://www.ti.com/lit/ds/symlink/ina233.pdf) uses SDA/SCL and
  PMBus Read Word without PEC. Alert example assumes default masks.
* [INA237](https://www.ti.com/lit/ds/symlink/ina237.pdf) and
  [INA238](https://www.ti.com/lit/ds/symlink/ina238.pdf) use SDA/SCL.
  [INA239](https://www.ti.com/lit/ds/symlink/ina239.pdf) uses CS, SCLK,
  MOSI and MISO. Wire SDI to MOSI and SDO to MISO if labeled that way.
  The TI ID check cannot detect every wiring fault or later SPI disconnect.
  Advanced examples estimate energy by sampling power in software.
* [INA2227](https://www.ti.com/lit/ds/symlink/ina2227.pdf),
  [INA4230](https://www.ti.com/lit/ds/symlink/ina4230.pdf) and
  [INA4235](https://www.ti.com/lit/ds/symlink/ina4235.pdf) read channel 1
  only. Keep continuous conversions enabled. No calibration register writes
  are needed for software current. CH1 alert examples only monitor the pin.

Run `c++ -std=c++11 tests/format.cpp -o /tmp/ina-format && /tmp/ina-format`
to check the conversion vectors. Before relying on a module, compare bus
voltage and both current polarities with a reference meter, try both ranges,
and verify alert polarity, threshold and clear on the actual board.

### Nordic I2C defaults in 0.6.1

The I2C bridges now use `Wire.begin()` on Nordic boards when called as
`sensor.begin()` or `sensor.beginI2c()`. This preserves a bus that the
application has already mapped. On a fresh ArduinoNRF 0.4.3 installation,
the [selected BSP variant](https://github.com/dunknowcoding/ArduinoNRF/tree/v0.4.3/hardware/arduinonrf/nrf52/variants)
sets the default logical pins.

| ArduinoNRF board option | SDA | SCL |
|---|---|---|
| xiao_nrf52840 | 4 | 5 |
| supermini_nrf52840 | 6 | 7 |
| devboard_nrf52833 | 26 | 27 |

These are BSP indices. Verify the exact carrier and connector before
wiring. Use pull-ups appropriate for the board's logic voltage. On
ArduinoNRF, pass both pins to request remapping. For example, existing
builds wired to 8 and 9 can explicitly use `sensor.begin(8, 9)`. Cores
without a two-pin overload keep their fixed bus. ESP32 retains its
previous GPIO 8/9 default, which may need overriding for other boards.

Open ina226_basic and use the serial monitor at 115200 baud. Check the
address and SCL/SDA with a logic analyzer before applying a load. A
successful compile does not establish sensor identity, wiring or accuracy.
