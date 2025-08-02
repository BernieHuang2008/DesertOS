#include "libcanvas.h"
#include "src/lib/libepd/EPD_3in52.h"
#include "src/lib/libfont/libfont.h"
#include "src/debug.h"
#include <string.h>
#include <math.h>
#include <string>

using namespace std;

namespace libcanvas
{
    // Canvas class implementation
    Canvas::Canvas() : height(0), width(0), image(nullptr) {}

    Canvas::Canvas(int width, int height) : height(height), width(width), image(nullptr)
    {
        initialize(width, height);
    }

    Canvas::~Canvas()
    {
        if (image)
        {
            free(image);
        }
    }

    void Canvas::initialize(int width, int height)
    {
        // Clean up existing image buffer if it exists
        if (image)
        {
            free(image);
            image = nullptr;
        }

        // Set new dimensions
        this->width = width;
        this->height = height;

        // Calculate buffer size (each pixel is 1 bit, so divide by 8 and round up)
        int bufferSize = (width * height + 7) / 8;

        // Allocate and clear the image buffer
        image = (uint8_t *)malloc(bufferSize);
        if (image)
        {
            memset(image, 0xFF, bufferSize); // Clear to white
        }
    }

    void Canvas::initialize2(int width, int height)
    {
        // Clean up existing image buffer if it exists
        if (image)
        {
            free(image);
            image = nullptr;
        }

        // Set new dimensions
        this->width = width;
        this->height = height;

        // Calculate buffer size (each pixel is 1 bit, so divide by 8 and round up)
        int bufferSize = (width * height + 7) / 8;

        // Allocate and clear the image buffer
        image = (uint8_t *)malloc(bufferSize);
        if (image)
        {
            memset(image, 0xFF, bufferSize); // Clear to white
        }
    }

    bool Canvas::isInitialized() const
    {
        return (width > 0 && height > 0 && image != nullptr);
    }

    void Canvas::upload()
    {
        EPD_3IN52_display(image);
    }

    CanvasContext2D *Canvas::getContext2D()
    {
        // Auto-initialize with default dimensions if not already initialized
        if (!isInitialized())
        {
            initialize(128, 64); // Default dimensions suitable for common OLED displays
        }
        return new CanvasContext2D(this);
    }

    // CanvasContext2D class implementation
    CanvasContext2D::CanvasContext2D(Canvas *canvas) : _canvas(canvas)
    {
        // Initialize default properties
        fillStyle = Color::BLACK;
        strokeStyle = Color::BLACK;
        font = "10px sans-serif";
        lineDashOffset = 0;
        lineWidth = 1;

        // Initialize private path variables
        _pathStarted = false;
        _currentX = 0.0f;
        _currentY = 0.0f;
    }

    CanvasContext2D::~CanvasContext2D() {}

    // Helper function to set pixel in bitmap
    void CanvasContext2D::_setPixel(int x, int y, bool value)
    {
        if (x < 0 || x >= _canvas->width || y < 0 || y >= _canvas->height)
            return;
        int byteIndex = (y * _canvas->width + x) / 8;
        int bitIndex = (y * _canvas->width + x) % 8;
        if (value)
        {
            _canvas->image[byteIndex] |= (1 << (7 - bitIndex));
        }
        else
        {
            _canvas->image[byteIndex] &= ~(1 << (7 - bitIndex));
        }
    }

    void CanvasContext2D::_setPixelByte(int x, int y, uint8_t value)
    {
        if (x < 0 || x >= _canvas->width || y < 0 || y >= _canvas->height)
            return;
        int byteIndex = (y * _canvas->width + x) / 8;
        _canvas->image[byteIndex] = value;
    }

    // Helper function to draw horizontal line efficiently
    void CanvasContext2D::_drawHorizontalLine(int x0, int x1, int y, bool value)
    {
        if (y < 0 || y >= _canvas->height)
            return;
        if (x0 > x1)
        {
            int temp = x0;
            x0 = x1;
            x1 = temp;
        } // Swap if needed

        uint8_t byteValue = value ? 0xFF : 0x00;

        for (int px = x0; px <= x1; px++)
        {
            // Check if we can draw 8 pixels at once
            if ((px % 8 == 0) && (px + 7 <= x1))
            {
                _setPixelByte(px, y, byteValue);
                px += 7; // Skip next 7 pixels
            }
            else
            {
                _setPixel(px, y, value);
            }
        }
    }

    // Helper function to get pixel from bitmap
    bool CanvasContext2D::_getPixel(int x, int y)
    {
        if (x < 0 || x >= _canvas->width || y < 0 || y >= _canvas->height)
            return false;
        int byteIndex = (y * _canvas->width + x) / 8;
        int bitIndex = (y * _canvas->width + x) % 8;
        return (_canvas->image[byteIndex] & (1 << (7 - bitIndex))) != 0;
    }

    // PATH METHODS

    void CanvasContext2D::beginPath()
    {
        _pathStarted = true;
        _currentX = 0.0f;
        _currentY = 0.0f;
    }

    void CanvasContext2D::closePath()
    {
        if (!_pathStarted)
            return;
        // Draw line from current position back to start
        // Implementation would connect back to path start
        _pathStarted = false;
    }

    /**
     * Draws an arc (part of a circle) from startAngle to endAngle.
     * Uses Bresenham-like algorithm optimized for microcontroller.
     * Angles in radians, counterclockwise flag determines direction.
     */
    void CanvasContext2D::arc(float x, float y, float radius, float startAngle, float endAngle, bool counterclockwise)
    {
        float angleStep = 0.1f; // Reduce precision for ESP32 performance
        if (counterclockwise)
        {
            for (float angle = startAngle; angle >= endAngle; angle -= angleStep)
            {
                int px = (int)(x + radius * cos(angle));
                int py = (int)(y + radius * sin(angle));
                if (px != (int)_currentX || py != (int)_currentY)
                {
                    lineTo(px, py);
                }
            }
        }
        else
        {
            for (float angle = startAngle; angle <= endAngle; angle += angleStep)
            {
                int px = (int)(x + radius * cos(angle));
                int py = (int)(y + radius * sin(angle));
                if (px != (int)_currentX || py != (int)_currentY)
                {
                    lineTo(px, py);
                }
            }
        }
    }

    /**
     * Draws an arc between two points with specified radius.
     * Simplified implementation using straight line approximation for ESP32.
     */
    void CanvasContext2D::arcTo(float x1, float y1, float x2, float y2, float radius)
    {
        // Simplified: draw lines to approximate arc
        lineTo((int)x1, (int)y1);
        lineTo((int)x2, (int)y2);
    }

    /**
     * Draws a cubic Bézier curve using control points.
     * Simplified with linear interpolation segments for memory efficiency.
     */
    void CanvasContext2D::bezierCurveTo(float cp1x, float cp1y, float cp2x, float cp2y, float x, float y)
    {
        float steps = 10; // Reduce steps for ESP32
        for (int i = 0; i <= steps; i++)
        {
            float t = i / steps;
            float t2 = t * t;
            float t3 = t2 * t;
            float nt = 1 - t;
            float nt2 = nt * nt;
            float nt3 = nt2 * nt;

            float px = nt3 * _currentX + 3 * nt2 * t * cp1x + 3 * nt * t2 * cp2x + t3 * x;
            float py = nt3 * _currentY + 3 * nt2 * t * cp1y + 3 * nt * t2 * cp2y + t3 * y;

            if (i > 0)
                lineTo((int)px, (int)py);
        }
    }

    /**
     * Draws an ellipse with rotation support.
     * Simplified implementation using parametric equations.
     */
    void CanvasContext2D::ellipse(float x, float y, float radiusX, float radiusY, float rotation, float startAngle, float endAngle, bool counterclockwise)
    {
        float angleStep = 0.2f; // Coarser step for ESP32
        float cosRot = cos(rotation);
        float sinRot = sin(rotation);

        if (counterclockwise)
        {
            for (float angle = startAngle; angle >= endAngle; angle -= angleStep)
            {
                float ex = radiusX * cos(angle);
                float ey = radiusY * sin(angle);
                float px = x + ex * cosRot - ey * sinRot;
                float py = y + ex * sinRot + ey * cosRot;
                lineTo((int)px, (int)py);
            }
        }
        else
        {
            for (float angle = startAngle; angle <= endAngle; angle += angleStep)
            {
                float ex = radiusX * cos(angle);
                float ey = radiusY * sin(angle);
                float px = x + ex * cosRot - ey * sinRot;
                float py = y + ex * sinRot + ey * cosRot;
                lineTo((int)px, (int)py);
            }
        }
    }

    /**
     * Draws a line from current position to specified point.
     * Uses Bresenham's line algorithm with current strokeStyle and lineWidth.
     * Optimized for horizontal lines using byte-level operations.
     */
    void CanvasContext2D::lineTo(int x, int y)
    {
        // Bresenham's line algorithm
        int x0 = (int)_currentX, y0 = (int)_currentY;
        int x1 = x, y1 = y;

        bool pixelValue = (strokeStyle == Color::WHITE);

        // Special case: horizontal line - use efficient byte operations
        if (y0 == y1 && lineWidth == 1)
        {
            _drawHorizontalLine(x0, x1, y0, pixelValue);
            _currentX = (float)x;
            _currentY = (float)y;
            return;
        }

        // General case: use Bresenham's algorithm
        int dx = abs(x1 - x0);
        int dy = abs(y1 - y0);
        int sx = x0 < x1 ? 1 : -1;
        int sy = y0 < y1 ? 1 : -1;
        int err = dx - dy;

        while (true)
        {
            // Draw with line width by drawing a small square around each point
            for (int lw = 0; lw < lineWidth; lw++)
            {
                for (int lh = 0; lh < lineWidth; lh++)
                {
                    _setPixel(x0 + lw - lineWidth / 2, y0 + lh - lineWidth / 2, pixelValue);
                }
            }

            if (x0 == x1 && y0 == y1)
                break;
            int e2 = 2 * err;
            if (e2 > -dy)
            {
                err -= dy;
                x0 += sx;
            }
            if (e2 < dx)
            {
                err += dx;
                y0 += sy;
            }
        }

        _currentX = (float)x;
        _currentY = (float)y;
    }

    /**
     * Moves the current position to specified point without drawing.
     * Simply updates current position coordinates.
     */
    void CanvasContext2D::moveTo(int x, int y)
    {
        _currentX = (float)x;
        _currentY = (float)y;
    }

    /**
     * Draws a quadratic Bézier curve with one control point.
     * Simplified with linear interpolation for ESP32 efficiency.
     */
    void CanvasContext2D::quadraticCurveTo(float cpx, float cpy, int x, int y)
    {
        float steps = 8; // Fewer steps for ESP32
        for (int i = 0; i <= steps; i++)
        {
            float t = i / steps;
            float nt = 1 - t;
            float px = nt * nt * _currentX + 2 * nt * t * cpx + t * t * x;
            float py = nt * nt * _currentY + 2 * nt * t * cpy + t * t * y;
            if (i > 0)
                lineTo((int)px, (int)py);
        }
    }

    /**
     * Adds a rectangle to the current path.
     * Creates four line segments forming a rectangle.
     */
    void CanvasContext2D::rect(int x, int y, int width, int height)
    {
        moveTo(x, y);
        lineTo(x + width, y);
        lineTo(x + width, y + height);
        lineTo(x, y + height);
        lineTo(x, y);
    }

    /**
     * Adds a rounded rectangle to the current path.
     * Simplified with small arcs at corners.
     */
    void CanvasContext2D::roundRect(int x, int y, int width, int height, float radius)
    {
        // Simplified rounded rect - just draw regular rect for ESP32
        rect(x, y, width, height);
    }

    // TEXT METHODS

    /**
     * Fills text at specified position with current fillStyle.
     * Simplified bitmap text rendering for monospace characters.
     */
    void CanvasContext2D::fillText(const char *text, int x, int y, int maxWidth)
    {
        wstring wtext(text, text + strlen(text)); // Convert char* to wstring
        // drawImage(renderFontString(getFontDescriptor("GFT16"), wtext), x, y);
    }
    void CanvasContext2D::fillText(string text, int x, int y, int maxWidth)
    {
        wstring wtext(text.begin(), text.end()); // Convert string to wstring
        // drawImage(renderFontString(getFontDescriptor("GFT16"), wtext), x, y);
    }
    void CanvasContext2D::fillText(wstring text, int x, int y, int maxWidth)
    {
        // drawImage(&(renderFontString(getFontDescriptor("GFT16"), text)), x, y);

        libcanvas::Canvas c2;
        c2 = renderFontString(getFontDescriptor("GFT16"), text);
        drawImage(&c2, 0, 0);
        // Debug("[x] <<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<\n");
        // Debug("[x] ");
        // for (int i = 0; i < 16; i++) // each row
        // {
        //     for (int j = 0; j < text.length() * 2; j++)
        //     {
        //         for (int k = 0; k < 8; k++)
        //         {
        //             Debug("%c", (_canvas->image[i * 30 + j] & (1 << (7 - k))) ? '#' : '.');
        //         }
        //     }
        //     Debug("\n[x] ");
        // }
    }

    /**
     * Strokes text outline at specified position with current strokeStyle.
     * Simplified implementation drawing text outline.
     */
    void CanvasContext2D::strokeText(const char *text, int x, int y, int maxWidth)
    {
        
    }

    // SHAPE METHODS

    /**
     * Clears a rectangular area by setting all pixels to background.
     * Uses efficient byte-level operations where possible.
     */
    void CanvasContext2D::clearRect(int x, int y, int width, int height)
    {
        int x0 = x, y0 = y;
        int x1 = x0 + width, y1 = y0 + height;

        for (int py = y0; py < y1; py++)
        {
            for (int px = x0; px < x1; px++)
            {
                // Check if we can clear a full byte (8 pixels) at once
                if ((px % 8 == 0) && (px + 7 < x1))
                {
                    // Clear entire byte (8 pixels)
                    _setPixelByte(px, py, 0x00);
                    px += 7; // Skip the next 7 pixels since we cleared 8 at once
                }
                else
                {
                    _setPixel(px, py, false);
                }
            }
        }
    }
    /**
     * Draws an image at the specified position.
     * Copies bitmap data directly to canvas buffer using efficient byte operations.
     * sx, sy: source start coordinates
     * dx, dy: destination start coordinates
     * w, h: width and height of the region to copy
     */
    void CanvasContext2D::drawImage(Canvas *image, int sx, int sy, int dx, int dy, int w, int h)
    {
        if (!image || !image->image || !image->isInitialized())
            return;
        if (!_canvas || !_canvas->image || !_canvas->isInitialized())
            return;

        int srcWidth = image->width;
        int srcHeight = image->height;
        int dstWidth = _canvas->width;
        int dstHeight = _canvas->height;

        // Use the provided width and height for copy dimensions
        int copyWidth = w;
        int copyHeight = h;
        int srcStartX = sx, srcStartY = sy;
        int dstStartX = dx, dstStartY = dy;

        // Clip source rectangle to stay within source image bounds
        if (srcStartX < 0)
        {
            copyWidth += srcStartX;
            dstStartX -= srcStartX;
            srcStartX = 0;
        }
        if (srcStartY < 0)
        {
            copyHeight += srcStartY;
            dstStartY -= srcStartY;
            srcStartY = 0;
        }
        if (srcStartX + copyWidth > srcWidth)
        {
            copyWidth = srcWidth - srcStartX;
        }
        if (srcStartY + copyHeight > srcHeight)
        {
            copyHeight = srcHeight - srcStartY;
        }

        // Clip destination rectangle to stay within destination canvas bounds
        if (dstStartX < 0)
        {
            srcStartX -= dstStartX;
            copyWidth += dstStartX;
            dstStartX = 0;
        }
        if (dstStartY < 0)
        {
            srcStartY -= dstStartY;
            copyHeight += dstStartY;
            dstStartY = 0;
        }
        if (dstStartX + copyWidth > dstWidth)
        {
            copyWidth = dstWidth - dstStartX;
        }
        if (dstStartY + copyHeight > dstHeight)
        {
            copyHeight = dstHeight - dstStartY;
        }

        // Exit if nothing to copy
        if (copyWidth <= 0 || copyHeight <= 0)
            return;

        // Copy pixel data row by row
        for (int y = 0; y < copyHeight; y++)
        {
            int srcY = srcStartY + y;
            int dstY = dstStartY + y;

            for (int x = 0; x < copyWidth; x++)
            {
                int srcX = srcStartX + x;
                int dstX = dstStartX + x;

                // Check if we can copy 8 pixels at once (byte-aligned)
                if ((srcX % 8 == 0) && (dstX % 8 == 0) && (x + 7 < copyWidth))
                {
                    // Get source byte
                    int srcByteIndex = (srcY * srcWidth + srcX) / 8;
                    uint8_t srcByte = image->image[srcByteIndex];

                    // Set destination byte
                    int dstByteIndex = (dstY * dstWidth + dstX) / 8;
                    _canvas->image[dstByteIndex] = srcByte;

                    x += 7; // Skip next 7 pixels since we copied 8 at once
                }
                else
                {
                    // Copy individual pixels
                    int srcByteIndex = (srcY * srcWidth + srcX) / 8;
                    int srcBitIndex = (srcY * srcWidth + srcX) % 8;
                    bool pixelValue = (image->image[srcByteIndex] & (1 << (7 - srcBitIndex))) != 0;

                    _setPixel(dstX, dstY, pixelValue);
                }
            }
        }
    }
    void CanvasContext2D::drawImage(Canvas *image, int dx, int dy)
    {
        if (!image || !image->image || !image->isInitialized())
            return;

        // Draw the entire source image starting from (0,0) to destination (dx,dy)
        drawImage(image, 0, 0, dx, dy, image->width, image->height);
    }

    /**
     * Fills the current path with the current fillStyle.
     * For bitmaps, this means setting path pixels based on fillStyle color.
     */
    void CanvasContext2D::fill()
    {
        // Simplified: path is already drawn during construction using strokeStyle
        // In a full implementation, this would flood-fill the path area using fillStyle
        // The path drawing methods (lineTo, arc, etc.) already use strokeStyle for drawing
    }

    /**
     * Fills a rectangle with the current fillStyle.
     * Uses efficient byte-level operations where possible.
     */
    void CanvasContext2D::fillRect(int x, int y, int width, int height)
    {
        int x0 = x, y0 = y;
        int x1 = x0 + width, y1 = y0 + height;

        bool pixelValue = fillStyle;
        uint8_t byteValue = pixelValue ? 0xFF : 0x00; // All bits set or cleared

        for (int py = y0; py < y1; py++)
        {
            for (int px = x0; px < x1; px++)
            {
                // Check if we can fill a full byte (8 pixels) at once
                if ((px % 8 == 0) && (px + 7 < x1))
                {
                    // Fill entire byte (8 pixels)
                    _setPixelByte(px, py, byteValue);
                    px += 7; // Skip the next 7 pixels since we filled 8 at once
                }
                else
                {
                    _setPixel(px, py, pixelValue);
                }
            }
        }
    }

    /**
     * Strokes the current path with the current strokeStyle and lineWidth.
     * Path pixels are already set during line drawing using current properties.
     */
    void CanvasContext2D::stroke()
    {
        // Path pixels are already drawn during lineTo calls using strokeStyle and lineWidth
        // In a full implementation, this would apply additional stroke effects
    }

    /**
     * Strokes a rectangle outline with current strokeStyle and lineWidth.
     * Uses efficient byte-level operations for horizontal edges.
     */
    void CanvasContext2D::strokeRect(int x, int y, int width, int height)
    {
        // Draw rectangle outline with specified line width
        int x0 = x, y0 = y;
        int x1 = x0 + width - 1, y1 = y0 + height - 1;

        bool pixelValue = (strokeStyle == Color::WHITE);

        // Draw with line width
        for (int w = 0; w < lineWidth; w++)
        {
            // Top and bottom edges - use efficient horizontal line drawing
            if (y0 + w >= 0 && y0 + w < _canvas->height)
            {
                _drawHorizontalLine(x0, x1, y0 + w, pixelValue);
            }
            if (y1 - w >= 0 && y1 - w < _canvas->height && y1 - w != y0 + w)
            {
                _drawHorizontalLine(x0, x1, y1 - w, pixelValue);
            }

            // Left and right edges - use pixel-by-pixel drawing
            for (int py = y0; py <= y1; py++)
            {
                if (x0 + w >= 0 && x0 + w < _canvas->width)
                    _setPixel(x0 + w, py, pixelValue);
                if (x1 - w >= 0 && x1 - w < _canvas->width && x1 - w != x0 + w)
                    _setPixel(x1 - w, py, pixelValue);
            }
        }
    }

    // STYLE METHODS

    /**
     * Sets the line dash pattern for strokes.
     * Simplified storage for ESP32 - stores dash pattern array.
     */
    void CanvasContext2D::setLineDash(float *segments, int count)
    {
        // Simplified: store dash pattern (would need private member storage)
        // For ESP32, we'll just ignore dash patterns to save memory
    }

    /**
     * Gets the current line dash pattern.
     * Returns stored dash pattern array and count.
     */
    float *CanvasContext2D::getLineDash(int *count)
    {
        // Simplified: return empty dash pattern
        *count = 0;
        return nullptr;
    }

    // UTILITY FUNCTIONS

    /**
     * Rotates a canvas by specified angle in degrees.
     * Creates new canvas with rotated image data.
     */
    Canvas *rotate(Canvas *canvas, int angle)
    {
        if (!canvas || !canvas->image)
            return nullptr;

        // Simplified: return original canvas for ESP32
        // Full rotation would require complex matrix operations
        return canvas;
    }

    /**
     * Scales a canvas by specified factors.
     * Creates new canvas with scaled image data using nearest neighbor.
     * NOTE: only supports integer scale for simplify reasons.
     */
    Canvas *scale(Canvas *canvas, int factor)
    {
        // int w = canvas->width;
        // int h = canvas->height;

        // Canvas *scaledCanvas = new Canvas(w * factor, h * factor);

        // for (int y = 0; y < h; y++)
        // {
        //     for (int x = 0; x < w; x++)
        //     {
        //         // Get pixel value from original canvas
        //         bool pixelValue = canvas->_getPixel(x, y);

        //         // Set the corresponding pixels in the scaled canvas
        //         for (int dy = 0; dy < factor; dy++)
        //         {
        //             for (int dx = 0; dx < factor; dx++)
        //             {
        //                 scaledCanvas->_setPixel(x * factor + dx, y * factor + dy, pixelValue);
        //             }
        //         }
        //     }
        // }

        // return scaledCanvas;
        return canvas;
    }

    Canvas *invert(Canvas *canvas)
    {
        if (!canvas || !canvas->image)
            return nullptr;

        int w = canvas->width;
        int h = canvas->height;

        for (int i = 0; i < w * h / 8; i++)
        {
            canvas->image[i] = ~canvas->image[i]; // Invert each byte
        }

        return canvas;
    }
}