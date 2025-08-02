#include "main.h"
#include "src/debug.h"
#include "src/settings.h"

#include "src/lib/libepd/DEV_Config.h"
#include "src/lib/libepd/EPD_3in52.h"
#include "src/lib/libepd/imagedata.h"

namespace M_EPDisplay {
    int autorefresh_counter;

    void epdisplay_refresh(void* data) {
        int mode = *((int*)data); // MODE: 0=GC, 1=DU, 2=AUTO

        if (mode == 2) {    // AUTO mode
            Debug("[EPDisplay] Refresh mode: AUTO(%d): ", autorefresh_counter);
            autorefresh_counter++;
            if (autorefresh_counter >= DesertOS::Settings::AUTO_GC_INTERVAL) {
                autorefresh_counter = 0;
                mode = 0; // GC
            } else {
                mode = 1; // DU
            }
        }

        switch (mode) {
            case 0: // GC mode
                Debug("[EPDisplay] Refresh mode: GC\n");
                EPD_3IN52_lut_GC();
                break;
            case 1: // DU mode
                Debug("[EPDisplay] Refresh mode: DU\n");
                EPD_3IN52_lut_DU();
                break;
        }

        EPD_3IN52_refresh();
    }
}

namespace M_EPDisplay {
    DesertOS::EventListener listeners[] = {
        {DesertOS::Event::EPDISPLAY_REFRESH, epdisplay_refresh, nullptr, nullptr}
    };

    void init() {
        // hardware initialization
	    GPIO_Config();
        EPD_3IN52_Init();

        EPD_3IN52_display_NUM(EPD_3IN52_WHITE);
        EPD_3IN52_lut_GC();
        EPD_3IN52_refresh();

        EPD_3IN52_SendCommand(0x50);
        EPD_3IN52_SendData(0x17);
        Debug("[EPDisplay] EPD_3IN52 initialized and cleared.\n");

        // module initialization
        autorefresh_counter = 0;
    }

    void deinit() {

    }

    DesertOS::Module module = {
        "EPDisplay",
        init,
        deinit,
        listeners,
        1
    };
}