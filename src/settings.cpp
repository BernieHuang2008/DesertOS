#include "settings.h"

namespace DesertOS::Settings
{
    /* Morse */
    int INPUT_INTERVAL = 20;  // (ms), how often to check for input
    int END_ZERO_TIME = 1500; // (times), if 'zero' input lasts this long, consider it the end of a morse input
    int INPUT_THRESHOLD = 10; // Threshold for classifying dot/dash. -1 for auto-cluster
    int SPACE_THRESHOLD = 11; // Threshold for classifying space. -1 for auto-cluster
    bool USUAL_INPUT;         // 习惯数据, 1 for '-', 0 for '.'
    
    /* EPD */
    int AUTO_GC_INTERVAL = 24; // (times), how often to refresh the EPD in GC mode
}

namespace DesertOS
{
    const char *version = "0.1.0b";
    const char *build_date = __DATE__;
    const char *build_time = __TIME__;
}
