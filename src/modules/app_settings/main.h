#ifndef M_APP_SETTINGS_MAIN_H
#define M_APP_SETTINGS_MAIN_H

#include <functional>
#include "src/lib/libmorse/libmorse.h"
#include "src/lib/moduleMgr/moduleMgr.h"

namespace M_APP_SETTINGS {
    void init();
    void deinit();
    extern DesertOS::EventListener listeners[];
    extern DesertOS::Module module;
    
    extern bool isSettingValue;
    extern std::function<void(MorseProcessedResult*)> setValCallback;
};

#endif