#include "libfont.h"
#include "font12.h"
#include <SD.h>

#include "src/debug.h"

FontDescriptor getFontDescriptor(const char *fontName)
{
    if (strcmp(fontName, "GFT16") == 0)
    {
        FontDescriptor fontDesc = {
            FontType::FONT_TYPE_GFT16,
            16,                                 // Width
            16,                                 // Height
            nullptr,                            // No lut
            "/.desert/assets/fonts/16px-le.gft" // Path to GFT file
        };
        return fontDesc;
    }

    // no font found, return default Font12
    return Font12;
}

libcanvas::Canvas renderFontString(FontDescriptor fontDesc, wstring str)
{
    libcanvas::Canvas canvas;
    canvas.initialize(fontDesc.Width * str.length(), fontDesc.Height);

    int success = -1;
    switch (fontDesc.type)
    {
    case FONT_TYPE_GFT16:
        success = render_font16(SD, fontDesc.path, str, canvas.image);
        break;
    case FONT_TYPE_MEMLUT:
        render_fontdefault(str, canvas.image, fontDesc.Width / 8);
        success = str.length(); // assume success for MEMLUT
        break;
    }

    if (success <= 0)
    {
        Debug("[libFont] Failed to render font string '%ls' with font '%s'. Using backup font Font12 instead.\n", str.c_str(), fontDesc.path);
        render_fontdefault(str, canvas.image, fontDesc.Width / 8);
        return canvas;
    }

    return canvas;
}
