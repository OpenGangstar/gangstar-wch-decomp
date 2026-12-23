/*
 * The game's calls into the iPad's Objective-C application object (iPad HD
 * 1.0.0, 0x21060-0x210b8). Android's versions of both are in wrapper.cpp;
 * Android compiles nothing from this file.
 */
#if defined(__APPLE__)
#include "IPadFoundation.h"

// The object at 0x4f1a40, which its own initialiser (0x21184) stores. Its
// class is only known by its messages; the names are ours.
@interface Unknown4f1a40 : NSObject
- (void)buttonEventGet:(int)button;
@end

Unknown4f1a40* unknown4f1a40;

// Application.cpp reads these two; the application object's launch code
// (0x21184) stores them first, so this unit defines them.
class GSLoading;
GSLoading* gsLoading;   // 0x4f1a3c
bool isInterrupt;       // 0x4f1a54

extern "C" void appDeinit()
{
    [unknown4f1a40 buttonEventGet:1];
}

extern "C" void launchTwitter()
{
    [unknown4f1a40 buttonEventGet:0];
}
#endif
