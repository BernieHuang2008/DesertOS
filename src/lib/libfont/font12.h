#ifndef LIBFONT_FONT12_H
#define LIBFONT_FONT12_H

#include "libfont.h"
#include <string>

extern FontDescriptor Font12;
extern const uint8_t Font12_Table[];

void render_fontdefault(std::wstring str, uint8_t *image, int charWidth);

#endif
