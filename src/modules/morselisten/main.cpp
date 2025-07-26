#include "main.h"
#include "src/lib/libmorse/libmorse.h"
#include "morse_listen.h"
#include "src/debug.h"

namespace M_MorseListen {
    DesertOS::EventListener ChooseableListeners[] = {
        {
            DesertOS::Event::MAIN_LOOP,
            Morse_Listen_Loop,
            nullptr,
            nullptr
        }
    };
    bool listenloop_is_on = false;

    void listenloop_on() {
        if (!listenloop_is_on) {
            listenloop_is_on = true;
            DesertOS::addListener(&ChooseableListeners[0]);

            Morse_Listen_Init();
        }
    }
    void listenloop_off() {
        listenloop_is_on = false;
        DesertOS::removeListener(&ChooseableListeners[0]);
    }

    void listenloop_interrupt(void*) {
        if (digitalRead(MORSE_INPUT_PIN) && !listenloop_is_on) {
            listenloop_on();
        }
    }
}

namespace M_MorseListen {
    DesertOS::EventListener listeners[] = {
        {
            DesertOS::Event::MAIN_LOOP,
            listenloop_interrupt,
            nullptr,
            nullptr
        }
    };

    void init() {
        Morse_Listen_Config(20, 1500, [](MorseProcessedResult result) {
            listenloop_off();
            DesertOS::triggerEvent(DesertOS::Event::ON_MORSE_INPUT, (void*)&result);
        });
    }

    void deinit() {
        listenloop_off();
    }

    DesertOS::Module module = {
        "MorseListen",
        init,
        deinit,
        listeners,
        1
    };
}