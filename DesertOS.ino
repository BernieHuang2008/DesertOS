#include "src/lib/libepd/DEV_Config.h"
#include "src/lib/libepd/EPD_3in52.h"
#include "src/lib/libcanvas/GUI_Paint.h"
#include "src/lib/libepd/imagedata.h"

#include "src/lib/moduleMgr/moduleMgr.h"
#include "src/modules/morselisten/main.h"
#include "src/modules/morsecmd/main.h"

#include <stdlib.h>


UBYTE *BlackImage;

void setup() {
    // init EPD
    DEV_Module_Init();
    EPD_3IN52_Init();

    EPD_3IN52_display_NUM(EPD_3IN52_WHITE);
    EPD_3IN52_lut_GC();
    EPD_3IN52_refresh();

    EPD_3IN52_SendCommand(0x50);
    EPD_3IN52_SendData(0x17);
    // // init Morse
    // Morse_Init();
    // Morse_Listen_Config(20, 1500, morse_callback);
    // Morse_Listen_Init();

    // Init Paint
    /* you have to edit the startup_stm32fxxx.s file and set a big enough heap size */
    UWORD Imagesize = ((EPD_3IN52_WIDTH % 8 == 0)? (EPD_3IN52_WIDTH / 8 ): (EPD_3IN52_WIDTH / 8 + 1)) * EPD_3IN52_HEIGHT;
    if((BlackImage = (UBYTE *)malloc(Imagesize)) == NULL) {
        printf("Failed to apply for black memory...\r\n");
    }

    printf("Paint_NewImage\r\n");
    Paint_NewImage(BlackImage, EPD_3IN52_WIDTH, EPD_3IN52_HEIGHT, 270, WHITE);
    Paint_Clear(WHITE);
    Paint_SelectImage(BlackImage);

    EPD_3IN52_display(BlackImage);
    EPD_3IN52_lut_GC();
    EPD_3IN52_refresh();

    // Module Init
    DesertOS::loadModule(&M_MorseListen::module);
    printf("Hello, earth");
    DesertOS::loadModule(&M_MorseCmd::module);
    printf("hello, bernie");
}

// void morse_callback(MorseProcessedResult result) {
//     // Display the morse signal and decoded message on the EPD
//     Paint_Clear(IMAGE_BACKGROUND);
    
//     Paint_DrawString_EN(10, 10, result.originSignal.c_str(), &Font16, 0xFF, 0x00);
//     Paint_DrawString_EN(10, 30, result.decodedMessage.c_str(), &Font16, 0xFF, 0x00);

//     EPD_3IN52_display(BlackImage);
//     EPD_3IN52_lut_GC();
//     EPD_3IN52_refresh();

//     delay(5000); // Display for 5 seconds
// }

/* The main loop -------------------------------------------------------------*/
void loop()
{
    DesertOS::triggerEvent(DesertOS::Event::MAIN_LOOP, nullptr);
}
