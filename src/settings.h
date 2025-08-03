#ifndef SETTINGS_H
#define SETTINGS_H

namespace DesertOS::Settings
{
    /* Morse */
    extern int INPUT_INTERVAL;
    extern int END_ZERO_TIME;
    extern int INPUT_THRESHOLD;
    extern int SPACE_THRESHOLD;
    extern bool USUAL_INPUT;

    /* EPD */
    extern int AUTO_GC_INTERVAL;
}

namespace DesertOS
{
    extern const char *version;
    extern const char *build_date;
    extern const char *build_time;
}

#endif