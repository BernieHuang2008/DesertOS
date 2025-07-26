#include "main.h"
#include "src/debug.h"

namespace M_Example {
}

namespace M_MorseCmd {
    DesertOS::EventListener listeners[] = {
        {DesertOS::Event::ON_MORSE_INPUT, morse_callback, nullptr, nullptr}
    };

    void init() {

    }

    void deinit() {

    }

    DesertOS::Module module = {
        "Example",
        init,
        deinit,
        listeners,
        1
    };
}