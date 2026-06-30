# AGENTS.md

## Cursor Cloud specific instructions

This repository is **ESP32-S3 firmware** (OpenGBW coffee grinder smart scale) built with the
**PlatformIO** toolchain + Arduino framework. There is no host/desktop/web app to run; the
"application" is firmware that is compiled into a flashable image (`firmware.bin`). Flashing and
runtime require physical hardware (ESP32-S3-DevKitC-1, HX711 load cell, OLED, rotary encoder), so
on a cloud VM the build itself is the end-to-end validation.

### Running PlatformIO
- `pio` is installed via `pip` into `~/.local/bin`, which is **not on `PATH`** by default. Either
  prepend it (`export PATH="$HOME/.local/bin:$PATH"`) or invoke via `python3 -m platformio ...`.
- The first build downloads the `espressif32` platform + xtensa toolchain + libs into
  `~/.platformio` (large, network-dependent). Subsequent builds are fast and incremental.

### Environments (see `platformio.ini`)
- `esp32_usb` (default): main firmware. Build: `pio run -e esp32_usb`.
- `debug`: same sources with debug build type. Build: `pio run -e debug`.
- `unit_test`: compiles only `src/main_test.cpp` (a serial calibration sketch). **This env does not
  link** on its own because `main_test.cpp` references `calibrationFactor`, which is defined in
  `src/scale.cpp` — and that file is excluded by the env's `build_src_filter`. This is a
  pre-existing source/config issue, not an environment problem.

### Lint / static analysis
- `pio check -e esp32_usb` runs cppcheck (auto-downloaded). It reports only low/medium style
  findings (0 high) and currently passes.

### Notes
- There is no real PlatformIO test suite (`test/` only contains a README), so `pio test` is not
  applicable.
