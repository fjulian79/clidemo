# clidemo

A demonstration and test bench for the `libcli` library, showcasing its capabilities in embedded projects.

## Features

- **Command-Line Interface**: Demonstrates how to implement a responsive CLI using `libcli`.
- **Command Registration**: Showcases automatic command registration via the `CLI_COMMAND(name)` macro.
- **Help Texts**: Every command brings its own text, used by `help` and `<command> -h`.
- **Stream-Based Transport**: Utilizes serial communication to interact with the CLI.
- **Optional Telnet Support**: On ESP32, a telnet server can be started, including command history and tab completion.
- **VT100 Terminal Support**: Implements selected VT100 sequences for enhanced terminal usability.
- **Unit Testing**: Includes a set of unit tests to validate the functionality of `libcli`.

## Changelog

See the [CHANGELOG](CHANGELOG.md) for a detailed list of changes and updates.

## Supported Boards

There is one PlatformIO environment per board, see [platformio.ini](platformio.ini):

| Family | Environments |
|---|---|
| STM32 | `nucleo_f103rb`, `nucleo_f446re` |
| ESP8266 | `nodemcu`, `esp-01`, `esp-01s` |
| ESP32 | `nodemcu-32s` (default), `lolin_d32`, `lolin_s2_mini`, `lolin_c3_mini`, `esp32-c6-super-mini` |
| Raspberry Pi Pico | `rpipico`, `rpipico2-arm` |

## Installation

You need [PlatformIO](https://platformio.org). Clone the repository, then build,
upload and open the serial monitor. Without `-e` the default environment is used:

```bash
git clone https://github.com/fjulian79/clidemo.git
cd clidemo
pio run -e nodemcu-32s -t upload
pio device monitor -e nodemcu-32s
```

## Usage

`help` lists all commands. The `dummy` commands have no help text on purpose, they
are used to test the tab completion:

```
cliDemo$ help
args          shows how arguments are parsed
bell          rings the bell of the serial console
dummy
dummy_1
...
echo          turns the echo of the serial console on or off
err           tests the return value of a command
help          lists all commands
info          shows the libCli configuration
led           controls the on board led
led_blink     makes the led blink, same as led b
led_off       turns the led off, same as led 0
led_on        turns the led on, same as led 1
list          lists the names of all registered commands
reset         resets the CPU
telnet        controls the telnet server, ESP32 only
test          runs the unit tests
ver           shows version information

Use '<command> -h' for details.
```

`-h` prints the entire text of a command. The same happens if it is called with
invalid arguments, e.g. `led x`:

```
cliDemo$ led -h
controls the on board led

led 0    turns it off
led 1    turns it on
led b    makes it blink
```

### Telnet

On the ESP32 the CLI is available via telnet as well. Start the server on the serial
console. It asks for the password of the WiFi, so it is neither visible nor stored in
the command history, and prints the IP address to connect to:

```
cliDemo$ telnet begin <ssid>
Password: ........
```

Telnet is not encrypted and there is no password, only use it in trusted networks.

### Unit Tests

`test` lists the available tests, `test all` runs all of them on the board.

## License
This project is licensed under the MIT License, see [LICENSE.txt](LICENSE.txt).
Versions up to 4.4.0 remain licensed under GPL-3.0.

## Author
Developed by **Julian Friedrich**. For contributions or issues, visit the [GitHub repository](https://github.com/fjulian79/clidemo).

## Contributions
Contributions are welcome! Feel free to submit issues or pull requests to improve the demo and enhance `libcli` usability.

---
> **Note:** This project is intended as a demonstration and testbench of `libcli` and may not be suitable for production use without modifications.

