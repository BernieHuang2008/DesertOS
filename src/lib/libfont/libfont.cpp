#include "libfont.h"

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
    canvas.initialize2(fontDesc.Width * str.length(), fontDesc.Height);
    int success = 0;

    switch (fontDesc.type)
    {
    case FONT_TYPE_GFT16:
        success = render_font16(SD, fontDesc.path, str, canvas.image);
        break;
    }

    if (success <= 0)
    {
        // canvas.image = fontDesc.table; // Use the pre-defined table for Font12
        Debug("[libFont] Failed to render font string '%ls' with font '%s'\n", str.c_str(), fontDesc.path);
        return canvas; // Return empty canvas
    }

    return canvas;
}
