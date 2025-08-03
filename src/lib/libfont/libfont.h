#ifndef LIBFONT_LIBFONT_H
#define LIBFONT_LIBFONT_H

#include "src/lib/libcanvas/libcanvas.h"
#include "libgft/libgft.h"

#include <string.h>
#include <string>
using namespace std;

enum FontType
{
    FONT_TYPE_MEMLUT,
    FONT_TYPE_GFT16,
};

struct FontDescriptorData_MEMLUT
{
    const uint8_t *table;
};

struct FontDescriptorData_GFT
{
    const char *path;
};

struct FontDescriptor
{
    FontType type;
    int Width;
    int Height;

    // varies by type
    const uint8_t *table; // For FONT_TYPE_MEMLUT
    const char *path;     // For FONT_TYPE_GFT*
};

extern FontDescriptor Font12; // Example & Reserve Font12

FontDescriptor getFontDescriptor(const char *fontName);
libcanvas::Canvas renderFontString(FontDescriptor fontDesc, wstring str);

#endif