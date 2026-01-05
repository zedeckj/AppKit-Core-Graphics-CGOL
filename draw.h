#ifndef DRAWH
#define DRAWH
#include <CoreGraphics/CoreGraphics.h>
#define WIDTH 1600
#define HEIGHT 1200

void main_init(void);
void main_draw(CGContextRef ctx, CGRect dirtyRect);
void main_tick(void);
#endif
