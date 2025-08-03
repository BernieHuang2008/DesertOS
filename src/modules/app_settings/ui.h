#ifndef M_APP_SETTINGS_UI_H
#define M_APP_SETTINGS_UI_H

#include "src/lib/libcanvas/libcanvas.h"

namespace M_APP_SETTINGS {
    void draw_main_ui();
    libcanvas::Canvas draw_option_morse(int highlight);
    libcanvas::Canvas draw_option_epd(int highlight);
    libcanvas::Canvas draw_option_system_info();
    libcanvas::Canvas draw_option_system_version();
};

#endif