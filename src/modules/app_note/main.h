#ifndef M_APP_NOTE_MAIN_H
#define M_APP_NOTE_MAIN_H

#include <string>
#include "src/lib/libmorse/libmorse.h"
#include "src/lib/moduleMgr/moduleMgr.h"

namespace M_APP_NOTE {
    void init();
    void deinit();
    extern DesertOS::EventListener listeners[];
    extern DesertOS::Module module;

    extern std::string note_content;
    extern std::string origin_content;
    extern std::string currPath;
    void start_quick_note();
};

#endif