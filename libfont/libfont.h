#ifndef LIBFONT_H
#define LIBFONT_H

#include "src/lib/libcanvas/libcanvas.h"

#include <string.h>

struct FontDescriptor {    
  const uint8_t *table;
  int Width;
  int Height;
};


extern FontDescriptor Font12; // Example & Reserve Font12

FontDescriptor getFontDescriptor(const char *fontName) {
    
    // no font found, return default Font12
    return Font12;
}

// TODO
libcanvas::Canvas renderFont_single(FontDescriptor font, char c) {
    libcanvas::Canvas canvas;
    canvas.initialize(font.Width, font.Height);

}

libcanvas::Canvas renderFont(FontDescriptor font, const char *text) {
    libcanvas::Canvas canvas;
    canvas.initialize(font.Width * strlen(text), font.Height);

    for (int i=0; i<strlen(text); i++) {
        char c = text[i];
        
    }

    return canvas;
}

#endif