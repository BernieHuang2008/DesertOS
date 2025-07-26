#ifndef LIBCANVAS_H
#define LIBCANVAS_H

struct Canvas {
    int width;
    int height;
    uint8_t* data; // Pointer to pixel data
};


Canvas* newCanvas(int width, int height);
void setPixel(Canvas* canvas, int x, int y, uint8_t color);
bool getPixel(Canvas* canvas, int x, int y);
void fillCanvas(Canvas* canvas, uint8_t color);

void copyCanvas(Canvas* src, Canvas* dest);


#endif