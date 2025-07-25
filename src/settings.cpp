#include "settings.h"

/* Morse */
int INPUT_INTERVAL = 20;  // (ms), how often to check for input
int END_ZERO_TIME = 1500; // (times), if 'zero' input lasts this long, consider it the end of a morse input
int DOTDASH_THRESHOLD = 10; // Threshold for classifying dot/dash. -1 for auto-cluster
bool USUAL_INPUT;  // 习惯数据, 1 for '-', 0 for '.'
