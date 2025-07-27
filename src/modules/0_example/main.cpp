#include "main.h"
#include "src/debug.h"

namespace M_Example {
}

namespace M_Example {
    DesertOS::EventListener listeners[] = {
        {DesertOS::Event::ON_MORSE_INPUT, nullptr, nullptr, nullptr}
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