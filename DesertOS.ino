#include <SD.h>
#include "src/lib/libepd/DEV_Config.h"
#include "src/lib/libepd/EPD_3in52.h"
#include "src/lib/libcanvas/libcanvas.h"
#include "src/debug.h"
#include "src/settings.h"

#include "src/lib/moduleMgr/moduleMgr.h"
#include "src/modules/morselisten/main.h"
#include "src/modules/morsecmd/main.h"
#include "src/modules/epdisplay/main.h"

void setup()
{
    DEV_Module_Init();
    Debug("[info] DesertOS Version %s\n", DesertOS::version);
    Debug("[info] Build Date: %s\n", DesertOS::build_date);
    Debug("[info] Build Time: %s\n", DesertOS::build_time);
    Debug("\n");
    Debug("[info] DesertOS initializing...\n");
    // init EPD
    EPD_3IN52_Init();

    EPD_3IN52_display_NUM(EPD_3IN52_WHITE);
    EPD_3IN52_lut_GC();
    EPD_3IN52_refresh();

    EPD_3IN52_SendCommand(0x50);
    EPD_3IN52_SendData(0x17);
    Debug("[info] EPD initialized.\n");

    // init SD
    SD.begin();

    // Module Init
    DesertOS::loadModule(&M_MorseListen::module);
    DesertOS::loadModule(&M_MorseCmd::module);
    DesertOS::loadModule(&M_EPDisplay::module);
    Debug("[info] Modules loaded.\n");

    Debug("[info] init complete.\n");
}

/* The main loop -------------------------------------------------------------*/
void loop()
{
    DesertOS::triggerEvent(DesertOS::Event::MAIN_LOOP);
}
