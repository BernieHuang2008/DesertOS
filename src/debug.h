#define DEBUG

#ifdef DEBUG
#include <stdio.h>
#define Debug printf
#else
#define Debug(...)
#endif
