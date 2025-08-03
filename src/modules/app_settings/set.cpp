#include "set.h"
#include "ui.h"
#include "main.h"
#include "src/lib/libmorse/libmorse.h"
#include "src/lib/libcanvas/libcanvas.h"
#include "src/lib/moduleMgr/moduleMgr.h"
#include "src/debug.h"
#include "src/settings.h"
#include <string>
using namespace std;

namespace M_APP_SETTINGS
{
    void _chval(int *x)
    {
        isSettingValue = true;
        setValCallback = [x](MorseProcessedResult *result)
        {
            if (result == nullptr || result->originSignal.empty())
                return;

            int sub_or_add = (result->originSignal[0] == '.' ? -1 : 1);
            int value = result->originSignal.length() - 1;
            int newVal = *x + sub_or_add * pow(10, value);
            *x = newVal;
        };
    }
    void _chval(bool *x)
    {
        isSettingValue = true;
        setValCallback = [x](MorseProcessedResult *result)
        {
            if (result == nullptr || result->decodedMessage.empty())
                return;

            bool newVal = (result->decodedMessage[0] == '-');
            *x = newVal;
        };
    }

    void set_option_morse(string option)
    {
        const char *hint;
        const char *hint0 = "       ! UNCHANGEABLE !       ";
        const char *hint1 = "* (-)Add/(.)Sub, len for exp  ";
        const char *hint2 = "* (-)True/(.)False            ";
        const char *hint3 = "            Saved!            ";
        if (option == "1")
        {
            // _chval(&DesertOS::Settings::INPUT_INTERVAL);
            hint = hint0;
        }
        else if (option == "2")
        {
            // _chval(&DesertOS::Settings::END_ZERO_TIME);
            hint = hint0;
        }
        else if (option == "3")
        {
            _chval(&DesertOS::Settings::INPUT_THRESHOLD);
            hint = hint1;
        }
        else if (option == "4")
        {
            _chval(&DesertOS::Settings::SPACE_THRESHOLD);
            hint = hint1;
        }
        else if (option == "5")
        {
            _chval(&DesertOS::Settings::USUAL_INPUT);
            hint = hint2;
        }
        else if (option == "666")   // success
        {
            hint = hint3;
        }
        else
        {
            return;
        }

        // Redraw the Morse Input options page
        libcanvas::Canvas canvas = draw_option_morse(stoi(option) - 1);
        auto ctx = canvas.getContext2D();
        ctx->fillStyle = libcanvas::Color::WHITE;
        ctx->font = "font12";
        ctx->fillText(hint, 0, 348);
        canvas.upload();
        DesertOS::triggerEvent(DesertOS::Event::EPDISPLAY_REFRESH, 2);
    }

    void set_option_epd(string option)
    {
        const char *hint;
        const char *hint1 = "* (-)Add/(.)Sub, len for exp  ";
        const char *hint2 = "* (-)True/(.)False            ";
        const char *hint3 = "            Saved!            ";
        if (option == "1")
        {
            _chval(&DesertOS::Settings::AUTO_GC_INTERVAL);
            hint = hint1;
        }
        else if (option == "666")   // success
        {
            hint = hint3;
        }
        else
        {
            return;
        }

        // Redraw the Morse Input options page
        libcanvas::Canvas canvas = draw_option_morse(stoi(option) - 1);
        auto ctx = canvas.getContext2D();
        ctx->fillStyle = libcanvas::Color::WHITE;
        ctx->font = "font12";
        ctx->fillText(hint, 0, 348);
        canvas.upload();
        DesertOS::triggerEvent(DesertOS::Event::EPDISPLAY_REFRESH, 2);
    }
}