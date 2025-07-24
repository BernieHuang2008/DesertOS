#ifndef LIBEPDX_CONTROL_H
#define LIBEPDX_CONTROL_H


/*
 * [libepdx_control.h]
 * 
 * METHODS:
 * - [API] Init: Initializes the e-Paper display and related hardware.
 * - [API] ClearScreen: Clears the e-Paper display.
 * - [API] RefreshScreen: Refreshes the e-Paper display using REFRESH_AUTO mode.
 * - [API] RefreshScreen(int mode): Refreshes the e-Paper display with a specified mode (GC, DU, or AUTO).
 * - [LOW API] SendCommand: Sends a command to the e-Paper display.
 * - [LOW API] SendData: Sends data to the e-Paper display.
 */

#include "epdbasic/DEV_Config.h"
#include "epdbasic/EPD_3in52.h"

// #define DEBUG


namespace libepdx {
    /* Settings */
    const int REFRESH_GC_COUNT = 24; // Refresh count for GC waveform


    /* Constants */
    const int REFRESH_AUTO = 0;
    const int REFRESH_GC = 1;
    const int REFRESH_DU = 2;

    /* Variables */
    int refreshCounter = 0; // Counter for refresh cycles


    /* Methods */
    void Init() {
        // Library Init
        refreshCounter = 0;

        // Hardware Init
        GPIO_Config();
        EPD_3IN52_Init();

#ifdef DEBUG
        Serial.begin(115200);
        Serial.println("libepdx initialized");
#endif
    }

    void ClearScreen() {
        EPD_3IN52_display_NUM(EPD_3IN52_WHITE);
    }

    // Refresh(Auto)
    void RefreshScreen() {
        if (refreshCounter++ >= REFRESH_GC_COUNT) {
            EPD_3IN52_lut_GC();
            refreshCounter = 0;
        } else {
            EPD_3IN52_lut_DU();
        }
    }

    void RefreshScreen(int mode) {
        switch (mode) {
            case REFRESH_GC:
                refreshCounter = 0;
                EPD_3IN52_lut_GC();
                break;
            case REFRESH_DU:
                EPD_3IN52_lut_DU();
                break;
            case REFRESH_AUTO:
                RefreshScreen();
                break;
        }
    }

    void SendCommand(UBYTE command) {
        EPD_3IN52_SendCommand(command);
    }

    void SendData(UBYTE data) {
        EPD_3IN52_SendData(data);
    }
};

#endif