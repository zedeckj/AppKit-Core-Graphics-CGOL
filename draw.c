#include "draw.h"

static uint8_t front[WIDTH * HEIGHT] = {0};
static uint8_t back[WIDTH * HEIGHT] = {0};

#define ALIVE 0xFF

void main_init(void) {
	for (int i = HEIGHT/8; i < HEIGHT * 7 / 8; i++) {
		for (int j = WIDTH/8; j < WIDTH * 7/8; j++) {
			int scarcity = fmax(2, (abs(HEIGHT / 2 - i) * abs(WIDTH / 2 - j))/500);
			back[j + i * WIDTH] = random() % scarcity ? 0 : ALIVE; 
		}
	}
}

void main_draw(CGContextRef ctx, CGRect dirtyRect) {
	struct CGDataProvider *prv = CGDataProviderCreateWithData(NULL, front, WIDTH * HEIGHT, NULL);	
	struct CGColorSpace *cs = CGColorSpaceCreateDeviceGray();
	struct CGImage *img = CGImageCreate(
			WIDTH, 
			HEIGHT, 
			8, 
			8, 
			WIDTH, 
			cs,
			kCGImageAlphaNone,
			prv,
			NULL,
			false,
			kCGRenderingIntentDefault);

	CGDataProviderRelease(prv);
	CGColorSpaceRelease(cs);
	
	CGContextDrawImage(ctx, dirtyRect, img);
	
	CGImageRelease(img);
}


void main_tick(void) {
	for (int y = 1; y < HEIGHT - 1; y++) {
		for (int x = 1; x < WIDTH - 1; x++) {
			int neighbors = 0;
			int abs = x + WIDTH * y;
		 	for (int io = -1; io < 2; io++) {
				for (int jo = -1; jo < 2; jo++) {
					if (back[abs + io * WIDTH + jo]) {
						if (++neighbors == 4) break;
					}
				}
			}	
			if (back[abs]) {
				if (neighbors == 3 || neighbors == 2) front[abs] = ALIVE;
				else front[abs] = 0;
			}
			else {
				if (neighbors == 3) front[abs] = ALIVE;
				else front[abs] = 0;
			}
		}
	}
	memcpy(back, front, WIDTH * HEIGHT);
}
