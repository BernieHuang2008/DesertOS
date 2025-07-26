#ifndef MODULE_EPDISPLAY_MAIN_H
#define MODULE_EPDISPLAY_MAIN_H

#include "src/lib/moduleMgr/moduleMgr.h"

namespace M_EPDisplay {
    void init();
    void deinit();
    extern DesertOS::EventListener listeners[];
    extern DesertOS::Module module;
};

#endif