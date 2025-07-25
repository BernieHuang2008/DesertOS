#define DEBUG

#ifdef DEBUG
#define Debug printf
#else
#define Debug(...) (void)0
#endif
