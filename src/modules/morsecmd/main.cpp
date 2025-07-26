#include "main.h"
#include "src/lib/libmorse/libmorse.h"
#include "src/debug.h"

namespace M_MorseCmd {
    void morse_callback(void* data) {
        if (data != nullptr) {
            MorseProcessedResult* result = static_cast<MorseProcessedResult*>(data);
            
            if (result->decodedMessage.starts_with("/")) {
                Debug("[MorseCmd] Command: %s", result->decodedMessage.c_str());
                // Here you can handle the command, e.g., execute it or trigger an event
            }
        }
    }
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
        "MorseCmd",
        init,
        deinit,
        listeners,
        1
    };
}