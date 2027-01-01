# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.0.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [5.0.0] - 2027-01-01

### Added
- Help texts for all commands, except for the dummy commands
- Environment `rpipico2-arm` for the Raspberry Pi Pico 2. The one for its RISC-V cores is prepared but disabled, as the current toolchain is broken

### Changed
- Updated to libCli v5.0.0. The `help` command is the one of libCli now, invalid arguments print the help text of the command
- Telnet uses the telnet mode of libCli, so the command history and the tab completion work
- `telnet begin` asks for the WiFi password and shows dots only. Before, it was an argument, readable on the terminal and stored in the command history
- `test` without an argument only lists the available tests
- The license changed from GPL-3.0 to MIT. Versions up to 4.4.0 remain licensed under GPL-3.0
- All environments use the latest platforms, an older one which is installed already is not used anymore. The ESP32-C6 uses the official platform instead of pioarduino
- Renamed the environment `pico` to `rpipico`

### Fixed
- The LED of the ESP-01S
- WiFi passwords with more than 31 characters were truncated
- `telnet begin` failed until the next reset if the WiFi connection timed out before, the timeout is 10 instead of 5 seconds now
- The environment `lolin_d32` on case sensitive file systems
- Compiler warnings
- `args` crashed on STM32 and `info` showed `zu` instead of the number of commands

## [4.1.0] - 2026-03-07

### Added
- libCli unit tests

### Changed
- Updated to libcli v4.4.0
- Monitor filter configuration with "direct" for multiple environments
- Documentation updates and formatting improvements

### Fixed
- Function declaration for TelnetServer::info
- Whitespace issues cleanup

## [4.0.0] - 2025-02-08

### Added
- Telnet server support with optional configuration

### Changed
- Adopted to libcli v4.0.0
- Improved initialization of Serial()

### Fixed
- Monitor EOL configuration removed (was causing issues)

## [3.1.0] - 2024-09-12

### Added
- Raspberry Pi Pico board support

## [3.0.0] - 2023-01-25

### Added
- Support for more target platforms
- New library features integration

### Changed
- Updated to libcli v3.0.0
- Adopted to recent changes in libgeneric and platformio

### Removed
- Old version script

## [2.0.0] - 2021-05-24

### Added
- NodeMCU environment configuration
- git-version.py script to generate version header
- Generic code support for both STM32 and ESP8266

### Changed
- Code made generic across multiple platforms

### Removed
- Git submodules

## [1.0.0] - 2020-05-01

### Added
- Arduino framework support
- Command to test arguments
- Help command functionality
- JLink debug configuration

### Changed
- Converted to Arduino framework
- Updated to new libcli version and API
- Migrated to PlatformIO project structure
- Now using BSP for hardware access

### Fixed
- Various bug fixes for functionality
- Type fixes

## [0.1.0] - 2019-04-14

### Added
- Initial commit with Eclipse project
- Basic CLI demo functionality
- Configuration command (cfg)
- Support for Nucleo STM32F103RB eval board

[5.0.0]: https://github.com/fjulian79/clidemo/compare/v4.4.0...v5.0.0
[4.0.0]: https://github.com/fjulian79/clidemo/compare/v3.1.0...v4.0.0
[3.1.0]: https://github.com/fjulian79/clidemo/compare/v3.0.0...v3.1.0
[3.0.0]: https://github.com/fjulian79/clidemo/compare/v2.0.0...v3.0.0
[2.0.0]: https://github.com/fjulian79/clidemo/compare/v1.0.0...v2.0.0
[1.0.0]: https://github.com/fjulian79/clidemo/compare/v0.1.0...v1.0.0
[0.1.0]: https://github.com/fjulian79/clidemo/releases/tag/v0.1.0
