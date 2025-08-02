#ifndef LIBCANVAS_H
#define LIBCANVAS_H
#include <stdint.h>
#include <string>

using namespace std;

namespace libcanvas
{
    // Enums for canvas properties
    enum Color
    {
        BLACK = 0,
        WHITE = 1
    };

    // Forward declarations
    class Canvas;
    class CanvasContext2D;

    class Canvas
    {
    public:
        int height;
        int width;
        uint8_t *image; // image is a uint8_t array where every bit represents a pixel.

        Canvas();
        Canvas(int width, int height);
        ~Canvas();

        void initialize(int width, int height);
        void initialize2(int width, int height);
        bool isInitialized() const;
        void upload();

        CanvasContext2D *getContext2D();
    };

    class CanvasContext2D
    {
    private:
        Canvas *_canvas;

        // Private path state variables
        bool _pathStarted;
        float _currentX, _currentY;

        // Helper methods
        void _setPixel(int x, int y, bool value);
        void _setPixelByte(int x, int y, uint8_t value);
        void _drawHorizontalLine(int x0, int x1, int y, bool value);
        bool _getPixel(int x, int y);

    public:
        // Properties
        Color fillStyle;
        Color strokeStyle;
        std::string font;
        int lineDashOffset;
        int lineWidth;

        CanvasContext2D(Canvas *canvas);
        ~CanvasContext2D();

        // 1. Path methods (used between beginPath and closePath)
        void beginPath();
        void closePath();
        void arc(float x, float y, float radius, float startAngle, float endAngle, bool counterclockwise = false);
        void arcTo(float x1, float y1, float x2, float y2, float radius);
        void bezierCurveTo(float cp1x, float cp1y, float cp2x, float cp2y, float x, float y);
        void ellipse(float x, float y, float radiusX, float radiusY, float rotation, float startAngle, float endAngle, bool counterclockwise = false);
        void lineTo(int x, int y);
        void moveTo(int x, int y);
        void quadraticCurveTo(float cpx, float cpy, int x, int y);
        void rect(int x, int y, int width, int height);
        void roundRect(int x, int y, int width, int height, float radius);

        // 2. Text-related methods
        void fillText(const char *text, int x, int y, int maxWidth = -1);
        void fillText(string text, int x, int y, int maxWidth = -1);
        void fillText(wstring text, int x, int y, int maxWidth = -1);
        void strokeText(const char *text, int x, int y, int maxWidth = -1);

        // 3. Shape-related methods (direct drawing)
        void clearRect(int x, int y, int width, int height);
        void drawImage(Canvas *image, int dx, int dy, int sx, int sy, int sw, int sh);
        void drawImage(Canvas *image, int dx, int dy);
        void fill();
        void fillRect(int x, int y, int width, int height);
        void stroke();
        void strokeRect(int x, int y, int width, int height);

        // Text and Style
        void setLineDash(float *segments, int count);
        float *getLineDash(int *count);
    };

    Canvas *rotate(Canvas *canvas, int angle);
    Canvas *scale(Canvas *canvas, float scaleX, float scaleY);
};

#endif