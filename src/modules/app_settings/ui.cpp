#include "ui.h"

#include "src/lib/libepd/EPD_3in52.h"
#include "src/lib/libcanvas/libcanvas.h"
#include "src/lib/moduleMgr/moduleMgr.h"
#include "src/debug.h"
#include "src/settings.h"

#include <string>

void M_APP_SETTINGS::draw_main_ui()
{
    Debug("[AppSettings] Drawing main UI...\n");

    libcanvas::Canvas canvas;
    canvas.initialize(EPD_3IN52_WIDTH, EPD_3IN52_HEIGHT);
    auto ctx = canvas.getContext2D();

    // title
    ctx->fillStyle = libcanvas::Color::WHITE;
    ctx->fillText("   Settings    ", 0, 16);

    // options
    ctx->fillStyle = libcanvas::Color::BLACK;
    ctx->font = "font12";
    ctx->fillText("1.Morse Input Options", 0, 46);
    ctx->fillText("2.EPD Options", 0, 66);
    ctx->fillText("3.System Info", 0, 86);
    ctx->fillText("4.System Version", 0, 106);

    // upload
    canvas.upload();
    DesertOS::triggerEvent(DesertOS::Event::EPDISPLAY_REFRESH, 2);
}

libcanvas::Canvas M_APP_SETTINGS::draw_option_morse(int highlight)
{
    Debug("[AppSettings] Drawing Morse Input options...\n");

    libcanvas::Canvas canvas;
    canvas.initialize(EPD_3IN52_WIDTH, EPD_3IN52_HEIGHT);
    auto ctx = canvas.getContext2D();

    // title
    ctx->fillStyle = libcanvas::Color::WHITE;
    ctx->fillText("Morse Input Options", 0, 16);

    // options
    ctx->fillStyle = libcanvas::Color::BLACK;
    ctx->font = "font12";
    string list[] = {
        "1.Input Interval:  " + to_string(DesertOS::Settings::INPUT_INTERVAL),
        "2.End Zero Time:   " + to_string(DesertOS::Settings::END_ZERO_TIME),
        "3.Input Threshold: " + to_string(DesertOS::Settings::INPUT_THRESHOLD),
        "4.Space Threshold: " + to_string(DesertOS::Settings::SPACE_THRESHOLD),
        "5.Usual Input:     " + string(DesertOS::Settings::USUAL_INPUT ? "-(slash)" : ".(dot)"),
    };
    for (int i = 0; i < 5; i++) {
        if (i == highlight) {
            ctx->fillStyle = libcanvas::Color::WHITE; // Highlight selected option
        } else {
            ctx->fillStyle = libcanvas::Color::BLACK; // Normal color for other options
        }
        ctx->fillText(list[i], 0, 46 + i * 20);
    }

    return canvas;
}

libcanvas::Canvas M_APP_SETTINGS::draw_option_epd(int highlight)
{
    Debug("[AppSettings] Drawing EPD options...\n");

    libcanvas::Canvas canvas;
    canvas.initialize(EPD_3IN52_WIDTH, EPD_3IN52_HEIGHT);
    auto ctx = canvas.getContext2D();

    // title
    ctx->fillStyle = libcanvas::Color::WHITE;
    ctx->fillText("  EPD Options ", 0, 16);

    // options
    ctx->fillStyle = libcanvas::Color::BLACK;
    ctx->font = "font12";
    string list[] = {
        "1.Auto GC Interval: " + to_string(DesertOS::Settings::AUTO_GC_INTERVAL),
    };
    for (int i = 0; i < 1; i++) {
        if (i == highlight) {
            ctx->fillStyle = libcanvas::Color::WHITE; // Highlight selected option
        } else {
            ctx->fillStyle = libcanvas::Color::BLACK; // Normal color for other options
        }
        ctx->fillText(list[i], 0, 46 + i * 20);
    }

    return canvas;
}

libcanvas::Canvas M_APP_SETTINGS::draw_option_system_info()
{
    Debug("[AppSettings] Drawing System Info...\n");

    libcanvas::Canvas canvas;
    canvas.initialize(EPD_3IN52_WIDTH, EPD_3IN52_HEIGHT);
    auto ctx = canvas.getContext2D();

    // title
    ctx->fillStyle = libcanvas::Color::WHITE;
    ctx->fillText("  System Info ", 0, 16);

    // info
    ctx->fillStyle = libcanvas::Color::BLACK;
    ctx->font = "font12";
    ctx->fillText("Version:    " + string(DesertOS::version), 0, 46);
    ctx->fillText("Build Date: " + string(DesertOS::build_date), 0, 66);
    ctx->fillText("Build Time: " + string(DesertOS::build_time), 0, 86);

    return canvas;
}

libcanvas::Canvas M_APP_SETTINGS::draw_option_system_version()
{
    Debug("[AppSettings] Drawing System Version...\n");

    libcanvas::Canvas canvas;
    canvas.initialize(EPD_3IN52_WIDTH, EPD_3IN52_HEIGHT);
    auto ctx = canvas.getContext2D();

    // title
    ctx->fillStyle = libcanvas::Color::WHITE;
    ctx->fillText("System Version ", 0, 16);

    // version info
    ctx->fillStyle = libcanvas::Color::BLACK;
    ctx->font = "font12";
    ctx->fillText("System:     Desert OS", 0, 46);
    ctx->fillText("Version: " + string(DesertOS::version), 0, 66);
    ctx->fillText("Build Date: " + string(DesertOS::build_date), 0, 86);
    ctx->fillText("Build Time: " + string(DesertOS::build_time), 0, 106);

    return canvas;
}