#ifndef MODULE_MORSELISTEN_MAIN_H
#define MODULE_MORSELISTEN_MAIN_H

#include "src/lib/moduleMgr/moduleMgr.h"

namespace M_MorseListen {
    void init();
    void deinit();
    extern DesertOS::EventListener listeners[];
    extern DesertOS::Module module;
};

#endif