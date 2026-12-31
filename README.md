# Dorm Monitor

An ESP32-based environmental monitor that measures **CO₂, temperature, humidity and light** in my dorm room, shows live readings on a small screen, and logs timestamped data to an SD card.

I share a small dorm room and wanted real data on what the air is like overnight, so I'm building a device to measure it.

**Status:** Working breadboard prototype (December 2026). Custom PCB and enclosure in progress.

---

## Features

- Reads CO₂ (ppm), temperature (°C), humidity (%) and light (lux)
- Live readings on a 0.96" OLED display, with the current time
- Logs a timestamped reading to `log.csv` on a microSD card every 30 seconds
- Real-time clock with a backup battery, so timestamps stay correct when unplugged
- Sends the same data over USB for a live dashboard on a laptop
- Runs fully offline, with Wi-Fi off, to stay within campus housing network rules

## Hardware

| Part | Purpose | Connection |
|---|---|---|
| Seeed Studio XIAO ESP32-S3 | Microcontroller | USB-C |
| Sensirion SCD41 module | CO₂, temperature, humidity | I2C (0x62) |
| BH1750 (GY-302) | Light level | I2C (0x23) |
| SSD1306 0.96" OLED | Display | I2C (0x3C) |
| DS3231 RTC module + CR2032 | Real-time clock | I2C (0x68) |
| microSD card module | Data logging | SPI |

## Wiring

All four I2C devices share the same bus:

| Signal | XIAO pin |
|---|---|
| Power (3.3 V) | 3V3 |
| Ground | GND |
| SDA | D4 |
| SCL | D5 |

The SD card module uses SPI and is powered from 5 V:

| SD module | XIAO pin |
|---|---|
| VCC | 5V |
| GND | GND |
| SCK | D8 |
| MISO | D9 |
| MOSI | D10 |
| CS | D2 |

## Firmware

Written in C++ with the Arduino IDE. The `firmware/` folder contains each step of the build:

| File | What it does |
|---|---|
| `hello_xiao.ino` | First test: prints over USB |
| `light_sensor_test.ino` | Reads the BH1750 light sensor |
| `co2_sensor_test.ino` | Reads the SCD41 (based on Sensirion's example) |
| `sensors_combined.ino` | Reads both sensors and outputs CSV |
| `monitor_with_screen.ino` | Adds the OLED display |
| `dorm_monitor.ino` | **Main program:** sensors, display, clock and SD logging |

**Libraries used:** Sensirion I2C SCD4x, BH1750 (Christopher Laws), Adafruit SSD1306, Adafruit GFX, RTClib (Adafruit).

## Data format

Each line in `log.csv` looks like this:

```
timestamp,co2_ppm,temp_c,humidity_pct,light_lux
2026-12-31 17:15:30,905,22.8,41.0,12
```

## Design notes

- **Offline by design.** UGA housing doesn't support smart-home devices on residence-hall Wi-Fi, so the monitor stores data on an SD card and sends it over USB instead of using Wi-Fi.
- **Shared I2C bus.** Four devices use the same two signal wires, which keeps the wiring and the future PCB simple.
- **Sensor placement.** The ESP32 runs warm, so on the PCB the CO₂ sensor will sit away from it to avoid skewing temperature and humidity readings.

## Roadmap

- [x] Solder headers and test each module
- [x] Breadboard prototype with all sensors, display, clock and SD logging
- [ ] Replace long jumper wires with short, organized connections
- [ ] Design a custom PCB in KiCad
- [ ] Design and 3D print an enclosure
- [ ] Collect several weeks of data
- [ ] Build a Python dashboard and analyze the results
- [ ] Explore battery power with sleep modes

## Author

Kei Watanabe, Electrical Engineering, University of Georgia
[LinkedIn](https://www.linkedin.com/in/kei-watanabe1)
