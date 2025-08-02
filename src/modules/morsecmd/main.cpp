#include "main.h"
#include "src/lib/libmorse/libmorse.h"
#include "src/lib/libcanvas/libcanvas.h"
#include "src/lib/libfont/libfont.h"
#include "src/debug.h"
#include <SD.h>

#include "src/lib/libepd/DEV_Config.h"
#include "src/lib/libepd/EPD_3in52.h"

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
                libcanvas::Canvas canvas;
                canvas.initialize(EPD_3IN52_WIDTH, EPD_3IN52_HEIGHT);
                auto ctx = canvas.getContext2D();

                wstring str = L"黄瓜你好你好你很好";
                libcanvas::Canvas c2;
                c2 = renderFontString(getFontDescriptor("GFT16"), str);
                ctx->drawImage(&c2, 0, 0);
                // ctx->fillStyle = libcanvas::Color::BLACK;
                // ctx->fillText(str, 0, 0, -1);
                canvas.upload();
                DesertOS::triggerEvent(DesertOS::Event::EPDISPLAY_REFRESH, 0);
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
        SD.begin();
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