#include "main.h"
#include "ui.h"
#include "set.h"
#include "src/lib/libmorse/libmorse.h"
#include "src/debug.h"
#include "src/settings.h"

namespace M_APP_SETTINGS
{
    enum PAGE
    {
        HOME,
        MORSE_INPUT_OPTIONS,
        EPD_OPTIONS,
        SYSTEM_INFO,
        SYSTEM_VERSION
    };

    PAGE currPage;
    bool isSettingValue;
    std::function<void(MorseProcessedResult *)> setValCallback = nullptr;

    void morse_callback(void *data)
    {
        if (data == nullptr)
            return;
        MorseProcessedResult *result = static_cast<MorseProcessedResult *>(data);

        if (!result->decodedMessage.starts_with("/")) // not a command
        {
            Debug("[AppSettings] Received Morse input: %s\n", result->decodedMessage.c_str());

            if (isSettingValue)
            {
                Debug("[AppSettings] Setting value: %s\n", result->decodedMessage.c_str());
                isSettingValue = false; // Reset after setting
                if (setValCallback)
                    setValCallback(result);
                result->decodedMessage = "666"; // reset to success code
            }

            if (result->decodedMessage == "BACK" || result->decodedMessage == "B")
            {
                Debug("[AppSettings] Going back to HOME page\n");
                currPage = PAGE::HOME;
                draw_main_ui();
                return;
            }

            if (currPage == PAGE::HOME)
            {
                Debug("[AppSettings] Selecting option '%s' in HOME page\n", result->decodedMessage.c_str());

                if (result->decodedMessage == "1")
                {
                    currPage = PAGE::MORSE_INPUT_OPTIONS;
                    draw_option_morse(-1).upload();
                }
                else if (result->decodedMessage == "2")
                {
                    currPage = PAGE::EPD_OPTIONS;
                    draw_option_epd(-1).upload();
                }
                else if (result->decodedMessage == "3")
                {
                    currPage = PAGE::SYSTEM_INFO;
                    draw_option_system_info().upload();
                }
                else if (result->decodedMessage == "4")
                {
                    currPage = PAGE::SYSTEM_VERSION;
                    draw_option_system_version().upload();
                }
                else
                {
                    return;
                }
                DesertOS::triggerEvent(DesertOS::Event::EPDISPLAY_REFRESH, 2);
                return;
            }
            else if (currPage == PAGE::MORSE_INPUT_OPTIONS)
            {
                set_option_morse(result->decodedMessage);
                return;
            }
        }
    }
}

namespace M_APP_SETTINGS
{
    DesertOS::EventListener listeners[] = {
        {DesertOS::Event::ON_MORSE_INPUT, morse_callback, nullptr, nullptr}};

    void init()
    {
        currPage = PAGE::HOME;
        isSettingValue = false;
        draw_main_ui();
    }

    void deinit()
    {
    }

    DesertOS::Module module = {
        "APP_SETTINGS",
        init,
        deinit,
        listeners,
        1};
}