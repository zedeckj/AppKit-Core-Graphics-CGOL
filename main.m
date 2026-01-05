#import <Cocoa/Cocoa.h>
#import <AppKit/AppKit.h>
#include "draw.h"

@interface AppView : NSView 
@end

@implementation AppView 

- (BOOL) isFlipped { 
	return YES;
}

- (void) drawRect: (NSRect) dirtyRect {
	[super drawRect:dirtyRect];
	CGContextRef ctx = [[NSGraphicsContext currentContext] CGContext];
	NSRect bounds = [self bounds];	
	main_draw(ctx, dirtyRect);
}

- (void) tick: (NSTimer *) timer {
	main_tick();
	[self setNeedsDisplay: YES];
}

@end

@interface AppDelegate : NSObject<NSApplicationDelegate> 
@end

@implementation AppDelegate
NSWindow *window;
NSTimer *timer;
- (void) applicationDidFinishLaunching: (NSNotification *)not {
	window = [[NSWindow alloc] initWithContentRect: NSMakeRect(0, 0, WIDTH, HEIGHT) 
										 styleMask: NSWindowStyleMaskTitled | NSWindowStyleMaskClosable | NSWindowStyleMaskMiniaturizable 
										 backing: NSBackingStoreBuffered 
										 defer: NO];
	window.title = @"Conway's Game of Life";
	[window center];
	[window makeKeyAndOrderFront: nil];
	
	AppView *view = [[AppView alloc] init];
	[window setContentView: view];
	[view release];

	timer = [NSTimer scheduledTimerWithTimeInterval: 0.1 
									 target: view
									 selector: @selector(tick:)
									 userInfo: nil									 
									 repeats: YES];	
	[timer retain];
	main_init();
	
}

- (BOOL) applicationShouldTerminateAfterLastWindowClosed: (NSApplication *) appl {
	return YES;
}

@end

int main(int argc, const char *argv[]) {
	[NSApplication sharedApplication];
	[NSApp setDelegate: [[AppDelegate alloc] init]];
	return NSApplicationMain(argc, argv);
}
