#include "main.h"
#include "src/lib/libmorse/libmorse.h"
#include "src/debug.h"

#include "src/modules/app_settings/main.h"

uint8_t *HGIMG;

namespace M_MorseCmd
{
    void morse_callback(void *data)
    {
        if (data != nullptr)
        {
            MorseProcessedResult *result = static_cast<MorseProcessedResult *>(data);

            if (result->decodedMessage.starts_with("/"))
            {
                Debug("[MorseCmd] Command: %s\n", result->decodedMessage.c_str());
                // Handle command
                if (result->decodedMessage == "/SET")
                {
                    Debug("[MorseCmd] Executing command: SET\n");
                    if (DesertOS::currApp != &M_APP_SETTINGS::module)
                    {
                        DesertOS::unloadModule(DesertOS::currApp);
                        DesertOS::currApp = &M_APP_SETTINGS::module;
                        DesertOS::loadModule(DesertOS::currApp);
                    }
                }
                else if (result->decodedMessage == "/QUIT" || result->decodedMessage == "/Q")
                {
                    Debug("[MorseCmd] Executing command: QUIT\n");
                    DesertOS::unloadModule(DesertOS::currApp);
                    DesertOS::currApp = nullptr;
                }
            }
        }
    }
}

namespace M_MorseCmd
{
    DesertOS::EventListener listeners[] = {
        {DesertOS::Event::ON_MORSE_INPUT, morse_callback, nullptr, nullptr}};

    void init()
    {
    }

    void deinit()
    {
    }

    DesertOS::Module module = {
        "MorseCmd",
        init,
        deinit,
        listeners,
        1};
}