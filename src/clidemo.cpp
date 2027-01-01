/*
 * clidemo, a example and test bench for my command line library libcli.
 *
 * Copyright (C) 2026 Julian Friedrich
 *
 * This file is licensed under the MIT License, see LICENSE.txt for
 * details.
 *
 * SPDX-License-Identifier: MIT
 *
 * This project is hosted on GitHub:
 *   https://github.com/fjulian79/clidemo
 * Please feel free to file issues, open pull requests, or contribute there.
 */

#include <Arduino.h>
#include <cli/cli.hpp>
#include <generic/generic.hpp>
#include <generic/task.hpp>

#include "version/version.h"
#include "telnetserver.hpp"

#include <stdio.h>
#include <stdint.h>

#ifdef ARDUINO_ARCH_ESP8266
/**
 * @brief Currently there is no common code to get the rx buffer size of the
 * default serial port, so we need platform dependant code here.
 *
 */
#define SERIAL_RX_BUFFER_SIZE       Serial.getRxBufferSize()
#endif

/**
 * @brief Needed for ESP32 and RP2040 build tarets.
 */
#ifndef SERIAL_RX_BUFFER_SIZE

/**
 * @brief Currently there is no common code to get the rx buffer size of the
 * default serial port, so we need platform dependant code here.
 *
 */
#define SERIAL_RX_BUFFER_SIZE       0
#endif

/**
 * @brief Used to define dummy commands for testing the command listing and
 * command completion functionality.
 * @arg   _name  The name of the dummy command, e.g. "foo"
 */
#define DUMMY_CMD(_name)                                            \
    CLI_COMMAND(_name) {                                            \
        ioStream.printf("Executed dummy command %s\n", #_name);     \
        return 0;                                                   \
    }

/**
 * @brief Defines the operational mode of the led.
 */
typedef enum{
	LED_STATIC = 0,
	LED_BLINK
}led_mode_t;

/**
 * @brief The global command line interface instance.
 */
Cli cli;

/**
 * @brief The global telnet server instance.
 */
TelnetServer telnetServer;

/**
 * @brief The operational mode of the led
 */
led_mode_t ledMode = LED_BLINK;

/**
 * @brief To blink the led .. wohoo
 */
Task ledTask(250);
Task serialTask(10);

/**
 * @brief Used to print version information.
 */
CLI_COMMAND(ver, "shows version information\n") {
    ioStream.printf("\n%s %s, Copyright (C) 2026 Julian Friedrich\n",
            VERSION_PROJECT, VERSION_GIT_SHORT);
    ioStream.printf("Build:           %s, %s\n", __DATE__, __TIME__);
    ioStream.printf("Git Repo:        %s\n", VERSION_GIT_REMOTE_ORIGIN);
    ioStream.printf("Revision:        %s\n", VERSION_GIT_LONG);
    ioStream.printf("libCli Version:  %s\n", CLI_VERSION);
    ioStream.printf("\n");
    ioStream.printf("Published under the MIT License, see LICENSE.txt for details.\n\n");

    return 0;
}

/**
 * @brief Used to control the on board led
 */
CLI_COMMAND(led,
    "controls the on board led\n"
    "\n"
    "led 0    turns it off\n"
    "led 1    turns it on\n"
    "led b    makes it blink\n") {
	if (argc != 1) {
		return CLI_USAGE;
	}

	if (*argv[0] == '0') {
		ledMode = LED_STATIC;
		digitalWrite(LED_BUILTIN, 0);
	} else if (*argv[0] == '1') {
		ledMode = LED_STATIC;
		digitalWrite(LED_BUILTIN, 1);
	} else if (*argv[0] == 'b') {
		ledMode = LED_BLINK;
	} else {
		return CLI_USAGE;
	}

	return 0;
}

/**
 * @brief Turns the LED on.
 * Does the same as "led 1", but is used to test command completion and command 
 * listing.
 */
CLI_COMMAND(led_on, "turns the led on, same as led 1\n") {
    ledMode = LED_STATIC;
    digitalWrite(LED_BUILTIN, 1);
    return 0;
}

/**
 * @brief Turns the LED off.
 * Does the same as "led 0", but is used to test command completion and command
 * listing.
 */
CLI_COMMAND(led_off, "turns the led off, same as led 0\n") {
    ledMode = LED_STATIC;
    digitalWrite(LED_BUILTIN, 0);
    return 0;
}

/**
 * @brief Makes the LED blink.
 * Does the same as "led b", but is used to test command completion and command
 * listing.
 */
CLI_COMMAND(led_blink, "makes the led blink, same as led b\n") {
    ledMode = LED_BLINK;
    return 0;
}

/**
 * @brief Used to list all registered commands.
 * This command is used to test the command listing functionality and to check 
 * if all commands are properly registered. Can also be used to check completion
 * as it shares the leading l with the led command and its friends.
 */
CLI_COMMAND(list, "lists the names of all registered commands\n") {
    cliCmd_t *pCmdTab = CliCommand::getTable();
    size_t cmdCnt = CliCommand::getCmdCnt();

    ioStream.printf("Registered Command's:\n");

    for(size_t i = 0; i < cmdCnt; i++){
        ioStream.printf("  %s\n", pCmdTab[i].name);
    }
    ioStream.print("\n");

    return 0;
}

/**
 * @brief Prints infos on lib cli
 */
CLI_COMMAND(info, "shows the libCli configuration\n") {
    #if HAS_WIFI_SUPPORT
    telnetServer.info(ioStream);
    #endif

    ioStream.printf("\nLib Cli Infos:\n");
    ioStream.printf("  libcli Version:              %s\n", CLI_VERSION);
    ioStream.printf("  CLI_COMMANDSIZ:              %d\n", CLI_COMMANDSIZ);
    ioStream.printf("  CLI_HISTORYSIZ:              %d\n", CLI_HISTORYSIZ);
    ioStream.printf("  CLI_ARGVSIZ:                 %d\n", CLI_ARGVSIZ);
    ioStream.printf("  CLI_PROMPT:                  %s\n", CLI_PROMPT);
    ioStream.printf("  CLI_BUFFEREDIO:              %d\n", CLI_BUFFEREDIO);
    ioStream.printf("  CLI_TAB_COMPLETION:          %d\n", CLI_TAB_COMPLETION);
    ioStream.printf("  CLI_TERMINAL_WIDTH:          %d\n", CLI_TERMINAL_WIDTH);
    ioStream.printf("  CLI_CMDTAB_SORTING_DEFAULT:  %d\n", CLI_CMDTAB_SORTING_DEFAULT);
    ioStream.printf("  SERIAL_RX_BUFFER_SIZE:       %d\n", SERIAL_RX_BUFFER_SIZE);
    ioStream.printf("  Supported commands:          %d\n", CLI_COMMANDS_MAX);
    ioStream.printf("  Registered commands:         %u\n",
        (unsigned int) CliCommand::getCmdCnt());
    ioStream.printf("  Dropped commands:            %u\n",
        (unsigned int) CliCommand::getDropCnt());
    ioStream.printf("\n");

    CliCommand::exec(ioStream, "list", nullptr, 0);

    return 0;
}

/**
 * @brief Used to test errors in a command.
 */
CLI_COMMAND(err,
    "tests the return value of a command\n"
    "\n"
    "err        returns -1\n"
    "err n      returns n, -127 is CLI_USAGE and prints this text\n") {
    int16_t val = -1;

    if (argc > 0) {
        val = strtol(argv[0],0 ,0);
        ioStream.printf("Got value %d\n", val);
    }

    return (int8_t) val;
}

/**
 * @brief Prints all provided arguments.
 */
CLI_COMMAND(args,
    "shows how arguments are parsed\n"
    "\n"
    "args [arg ...]    use quotes for an argument with spaces\n") {
    ioStream.printf("Recognized arguments:\n");
    for(size_t i = 0; i < argc; i++) {
        /* No %zu for size_t, the printf of the STM32 core does not know it */
        ioStream.printf("  argv[%u]: \"%s\"\n", (unsigned int) i, argv[i]);
    }

    return 0;
}

/**
 * @brief Used to change the echo mode of libcli
 */
CLI_COMMAND(echo,
    "turns the echo of the serial console on or off\n"
    "\n"
    "echo on|off\n") {
    bool state = true;

    if(argc != 1) {
        return CLI_USAGE;
    }

    if(strcmp(argv[0],"on") == 0) {
        state = true;
    } else if(strcmp(argv[0],"off") == 0) {
        state = false;
    } else{
        return CLI_USAGE;
    }

    cli.setEcho(state);
    ioStream.printf("Echo is now %s\n", argv[0]);

    return 0;
}

/**
 * @brief Rings the bell in the host terminal.
 */
CLI_COMMAND(bell, "rings the bell of the serial console\n") {
    cli.sendBell();
    ioStream.printf("Sent a bell cmd\n");

    return 0;
}

/**
 * @brief Trigger a CPU reset.
 * Thanks to the help text "reset -h" does not reset the CPU.
 */
CLI_COMMAND(reset, "resets the CPU\n") {
    ioStream.printf("Resetting the CPU ...\n");
    delay(100);

    #ifdef ARDUINO_ARCH_STM32

    NVIC_SystemReset();

    #elif ARDUINO_ARCH_ESP32 || ARDUINO_ARCH_ESP8266

    ESP.restart();

    #elif ARDUINO_ARCH_RP2040

    rp2040.reboot();

    #else

    ioStream.printf("ERROR: reset is not implemented for this platform.\n");

    #endif

    return 0;
}

/**
 * @brief Asks for a password, only a dot is shown for each character.
 *
 * Shows how a command reads input itself. What is read here is neither echoed
 * nor stored in the command history, unlike the arguments of a command. Enter
 * is always a single CR, the CliStream takes care of that.
 *
 * Nothing else is done while waiting, therefore it gives up if no key is
 * pressed for a while, e.g. because the terminal has been disconnected.
 *
 * @param ioStream  The stream of the command.
 * @param pBuf      The buffer for the password, always terminated.
 * @param size      The size of the buffer.
 *
 * @return true if it has been confirmed by Enter, false if it has been aborted
 *         by Ctrl+C or the timeout.
 */
bool readPassword(CliStream &ioStream, char *pBuf, size_t size) {
    const uint32_t timeout_ms = 30000;
    uint32_t lastKey = millis();
    size_t len = 0;

    ioStream.print("Password: ");

    while (millis() - lastKey < timeout_ms) {
        if (!ioStream.available()) {
            delay(1);
            continue;
        }

        char c = ioStream.read();
        lastKey = millis();

        if (c == '\r') {
            pBuf[len] = '\0';
            ioStream.print("\n");
            return true;
        } else if (c == 0x03) {
            /* Ctrl+C */
            break;
        } else if (c == '\b' || c == 0x7F) {
            if (len > 0) {
                len--;
                ioStream.print("\b \b");
            }
        } else if (c == 0x1B) {
            /* A cursor key or the like, e.g. ESC [ A. Wait for the rest of the
             * sequence and ignore it, it ends with a byte from 0x40 on */
            delay(10);
            int next = ioStream.read();
            if (next == '[' || next == 'O') {
                do {
                    next = ioStream.read();
                } while (next != -1 && next < 0x40);
            }
        } else if (c >= 0x20 && c < 0x7F) {
            if (len < size - 1) {
                pBuf[len++] = c;
                ioStream.print(".");
            } else {
                ioStream.print("\a");
            }
        }
    }

    memset(pBuf, 0, size);
    ioStream.print("\nAborted\n");
    return false;
}

/**
 * @brief Used to control the telnet server.
 */
CLI_COMMAND(telnet,
    "controls the telnet server, ESP32 only\n"
    "\n"
    "telnet begin ssid    asks for the password, connects to the WiFi and\n"
    "                     starts the server\n"
    "telnet info          shows the status\n") {
    if (argc == 2 && strcmp(argv[0], "begin") == 0) {
        #if HAS_WIFI_SUPPORT
        char password[TelnetServer::passwdSize];

        if (!readPassword(ioStream, password, sizeof(password))) {
            return -1;
        }

        telnetServer.wifiSetup(argv[1], password);
        memset(password, 0, sizeof(password));
        #endif

        telnetServer.begin();
        return 0;
    }

    if(argc == 1 && strcmp(argv[0], "info") == 0) {
        telnetServer.info(ioStream);
        ioStream.printf("\n");
        return 0;
    }

    return CLI_USAGE;
}

/**
 * @brief Dummy commands to check the command listing and command completion 
 * functionality. They have no help text on purpose, the help command only
 * shows their name.
 */
DUMMY_CMD(dummy);
DUMMY_CMD(dummy_2);
DUMMY_CMD(dummy_4);
DUMMY_CMD(dummy_3);
DUMMY_CMD(dummy_1);
DUMMY_CMD(dummy_long_3);
DUMMY_CMD(dummy_long_1);
DUMMY_CMD(dummy_long_2);
DUMMY_CMD(dummy_long_4);

/**
 * To test if disabled preprocessor blocks are handled correctly.
 */
#if 0

/**
 * @brief Dummy commands to check the dropCnt.
 *
 * The number of supporded commands is set in platformio.ini. 
 * if the number of registered commands exceeds the supported number of 
 * commands, the commands will be dropped and the drop count will be increased. 
 * This is used to check if the drop count is working correctly and if the 
 * library can handle more registered commands than supported.
 */
DUMMY_CMD(dummy_extra_1);
DUMMY_CMD(dummy_extra_2);
DUMMY_CMD(dummy_extra_3);

#endif

/**
 * @brief Platform-dependent serial initialization handler
 * 
 * Handles two different serial port types:
 * - USB CDC (RP2040, ESP32-S2/C3/C6 with USB): Serial only available when USB 
 *   is connected. Uses if(Serial) check to detect connection.
 * - Hardware UART (ESP32 classic, ESP8266, STM32): Serial always available, 
 *   no connection detection needed.
 */
void handleSerial(uint32_t now) {
    static enum {
        idle = 0,
        connected,
        initialized
    } serial_state = idle;

#if defined(ARDUINO_ARCH_RP2040) ||                                     \
    (defined(ARDUINO_USB_CDC_ON_BOOT) && ARDUINO_USB_CDC_ON_BOOT == 1)
    /* USB CDC boards - wait for USB connection */
    if (Serial && serial_state == idle) {
        Serial.begin(115200);
        serial_state = connected;
        return;
    }

    if (!Serial && serial_state != idle) {
        /* USB disconnected, reset to wait for reconnection */
        serial_state = idle;  
    }
#else
    /* Hardware UART boards - Serial always available */
    if (serial_state == idle) {
        Serial.begin(115200);
        /* Unclear if this while is necessary for hardware UART boards, has been
         * used in some examples to wait for the serial port to be ready.
         * As far as I can tell, it does not cause any issues on ESP32 classic, 
         * ESP8266, or STM32, so we can keep it for safety.
         */
        while (!Serial); 
        serial_state = connected;
        return;
    }
#endif

    if (serial_state == connected) {
        Serial.println();
        CliCommand::exec(Serial, "ver", nullptr, 0);
        Serial.printf(
            "Use the 'help' command to get a list of available commands.\n\n");
        cli.begin();
        serial_state = initialized;
    }

    if (serial_state == initialized) {
        cli.loop();
    }
}

void setup() {
    pinMode(LED_BUILTIN, OUTPUT);
    serialTask.setTaskFunction(handleSerial);
}

void loop() {
    uint32_t now = millis();

    if(ledTask.isScheduled(now)) {
        if (ledMode == LED_BLINK) {
            digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
        }
    }

    serialTask.loop(now);
    telnetServer.loop();
}