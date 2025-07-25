#ifndef MODULE_MORSECMD_MAIN_H
#define MODULE_MORSECMD_MAIN_H

#include "src/lib/moduleMgr/moduleMgr.h"

namespace M_MorseCmd {
    void init();
    void deinit();
    extern DesertOS::EventListener listeners[];
    extern DesertOS::Module module;
};

#endif