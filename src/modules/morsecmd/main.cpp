#include "main.h"
#include "src/lib/libcanvas/libcanvas.h"
#include "src/lib/libepd/EPD_3in52.h"
#include "src/lib/libmorse/libmorse.h"
#include "src/debug.h"

#include "src/lib/moduleMgr/moduleMgr.h"
#include "src/modules/app_settings/main.h"
#include "src/modules/app_note/main.h"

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
                /* Apps */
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
                else if (result->decodedMessage == "/N")
                {
                    Debug("[MorseCmd] Executing command: QuickNote\n");
                    if (DesertOS::currApp != &M_APP_NOTE::module)
                    {
                        DesertOS::unloadModule(DesertOS::currApp);
                        DesertOS::currApp = &M_APP_NOTE::module;
                        DesertOS::loadModule(DesertOS::currApp);
                        M_APP_NOTE::start_quick_note();
                    }
                }
                /* Internal Commands */
                else if (result->decodedMessage == "/BACK" || result->decodedMessage == "/B")
                {
                    Debug("[MorseCmd] Executing command: BACK\n");
                    DesertOS::triggerEvent(DesertOS::Event::ON_BACK_CMD);
                }
                else if (result->decodedMessage == "/QUIT" || result->decodedMessage == "/Q")
                {
                    Debug("[MorseCmd] Executing command: QUIT\n");
                    DesertOS::unloadModule(DesertOS::currApp);
                    DesertOS::currApp = nullptr;
                }
                else if (result->decodedMessage == "/X")
                {
                    Debug("[MorseCmd] Executing command: X\n");
                    DesertOS::triggerEvent(DesertOS::Event::EPDISPLAY_REFRESH, 0);
                }
                else if (result->decodedMessage == "/REF")
                {
                    libcanvas::Canvas canvas;
                    canvas.initialize(EPD_3IN52_WIDTH, EPD_3IN52_HEIGHT);
                    auto ctx = canvas.getContext2D();
                    ctx->fillStyle = libcanvas::Color::BLACK;
                    ctx->font = "font12";
                    ctx->fillText("---- Morse Code Reference ----", 0, 0);
                    ctx->fillText("A .-    B -...  C -.-.", 0, 30);
                    ctx->fillText("D -..   E .     F ..-.", 0, 45);
                    ctx->fillText("G --.   H ....  I ..", 0, 60);
                    ctx->fillText("J .---  K -.-   L .-..", 0, 75);
                    ctx->fillText("M --    N -.    O ---", 0, 90);
                    ctx->fillText("P .--.  Q --.-  R .-.", 0, 105);
                    ctx->fillText("S ...   T -     U ..-", 0, 120);
                    ctx->fillText("V ...-  W .--   X -..-", 0, 135);
                    ctx->fillText("Y -.--  Z --..", 0, 150);
                    ctx->fillText("0 ----- 1 .---- 2 ..---", 0, 180);
                    ctx->fillText("3 ...-- 4 ....- 5 .....", 0, 195);
                    ctx->fillText("6 -.... 7 --... 8 ---..", 0, 210);
                    ctx->fillText("9 ----.", 0, 225);
                    ctx->fillText("/ -..-. + -.-.", 0, 255);
                    canvas.upload();
                    DesertOS::triggerEvent(DesertOS::Event::EPDISPLAY_REFRESH, 2);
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