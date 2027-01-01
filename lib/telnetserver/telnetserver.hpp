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

 #ifndef _NETWORKING_HPP_
#define _NETWORKING_HPP_

#include <Arduino.h>

/**
 * @brief Used as central place to check if the platform has WiFi support.
 */
#ifdef ARDUINO_ARCH_ESP32

#define HAS_WIFI_SUPPORT    1

#endif

/**
 * @brief This class provides a simple telnet server.
 * On platforms without WiFi support this class will do nothing.
 */
class TelnetServer
{
    public:

        /**
         * @brief Buffer sizes including the terminator. A SSID has up to 32
         * characters, a WPA password up to 63 or 64 if it is a hex key.
         */
        static const size_t ssidSize = 33;
        static const size_t passwdSize = 65;

        /**
         * @brief Constructor does nothing special.
         */
        TelnetServer(void)
        {
            memset(ssid, 0, sizeof(ssid));
            memset(passwd, 0, sizeof(passwd));
            state = idle;
        }
        
        /**
         * @brief Sets the WiFi credentials.
         * @param ssid   The SSID of the WiFi network.
         * @param passwd The password of the WiFi network.
         */
        void wifiSetup(const char* ssid, const char* passwd);
        
        /**
         * @brief Starts the telnet server.
         * @return 0 on success, -1 on error.
         */
        int8_t begin(void);

        /**
         * @brief Tells if the WiFi connection is established.
         */
        bool wifiConnected(void);

        /**
         * @brief Tells if a client is connected.
         */
        bool clientConnected(void);
        
        /**
         * @brief Prints wifi and server infos to the given stream.
         */
        void info(Stream &ioStream = Serial);
    
        /**
         * @brief This function must be called in the loop() function.
         */
        void loop(void);

    private:

        /**
         * @brief The SSID of the WiFi network.
         */
        char ssid[ssidSize];

        /**
         * @brief The password of the WiFi network.
         */
        char passwd[passwdSize];
        
        /**
         * @brief Internal state of the telnet server.
         */
        enum {idle = 0, connecting, connected} state;
};

#endif /* _NETWORKING_HPP_ */