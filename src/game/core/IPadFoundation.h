/*
 * The parts of Apple's Foundation the iPad's Objective-C++ units use, declared
 * from the messages retail sends (selector, argument and result types). The
 * classes themselves are imports. Only the iPad build includes this.
 */
#ifndef WCH_CORE_I_PAD_FOUNDATION_H
#define WCH_CORE_I_PAD_FOUNDATION_H

#if defined(__APPLE__) && defined(__OBJC__)

typedef signed char BOOL;
#define YES ((BOOL)1)
#define NO ((BOOL)0)
#define nil 0

typedef unsigned int NSUInteger;
typedef int NSInteger;
struct _NSRange {
    NSUInteger location;
    NSUInteger length;
};
typedef struct _NSRange NSRange;

enum { NSASCIIStringEncoding = 1 };
enum { NSBackwardsSearch = 4 };
enum { NSDocumentDirectory = 9, NSUserDomainMask = 1 };
enum { NSOrderedAscending = -1, NSOrderedSame, NSOrderedDescending };

@class NSArray, NSData, NSDictionary, NSString;

@interface NSObject {
    Class isa;
}
+ (id)alloc;
@end

@interface NSString : NSObject
- (id)initWithCString:(const char*)text encoding:(NSUInteger)encoding;
- (NSRange)rangeOfString:(NSString*)text options:(NSUInteger)options;
- (NSString*)substringToIndex:(NSUInteger)index;
- (NSString*)stringByAppendingString:(NSString*)text;
- (BOOL)getCString:(char*)buffer maxLength:(NSUInteger)length encoding:(NSUInteger)encoding;
- (const char*)cString;
@end

@interface NSData : NSObject
+ (id)dataWithBytes:(const void*)bytes length:(NSUInteger)length;
- (const void*)bytes;
@end

@interface NSDate : NSObject
- (NSInteger)compare:(NSDate*)other;
@end

@interface NSArray : NSObject
- (id)objectAtIndex:(NSUInteger)index;
@end

@interface NSDictionary : NSObject
- (id)objectForKey:(id)key;
@end

@interface NSBundle : NSObject
+ (NSBundle*)mainBundle;
- (NSString*)executablePath;
- (NSString*)resourcePath;
@end

@interface NSFileManager : NSObject
+ (NSFileManager*)defaultManager;
- (NSDictionary*)fileAttributesAtPath:(NSString*)path traverseLink:(BOOL)traverse;
- (BOOL)createFileAtPath:(NSString*)path contents:(NSData*)data attributes:(NSDictionary*)attributes;
@end

@interface NSFileHandle : NSObject
+ (id)fileHandleForReadingAtPath:(NSString*)path;
+ (id)fileHandleForWritingAtPath:(NSString*)path;
+ (id)fileHandleForUpdatingAtPath:(NSString*)path;
- (NSData*)readDataOfLength:(NSUInteger)length;
- (void)writeData:(NSData*)data;
- (unsigned long long)offsetInFile;
- (unsigned long long)seekToEndOfFile;
- (void)seekToFileOffset:(unsigned long long)offset;
- (void)closeFile;
@end

extern "C" NSString* const NSFileModificationDate;
extern "C" NSArray* NSSearchPathForDirectoriesInDomains(NSUInteger directory, NSUInteger domains, BOOL expand);
extern "C" void NSLog(NSString* format, ...);

#endif
#endif
