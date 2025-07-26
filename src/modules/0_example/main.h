#ifndef MODULE_EXAMPLE_MAIN_H
#define MODULE_EXAMPLE_MAIN_H

#include "src/lib/moduleMgr/moduleMgr.h"

namespace M_Example {
    void init();
    void deinit();
    extern DesertOS::EventListener listeners[];
    extern DesertOS::Module module;
};

#endif