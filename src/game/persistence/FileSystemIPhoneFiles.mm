/*
 * The iPad's own half of FileSystemIPhone (iPad HD 1.0.0, 0x27208-0x27b64):
 * Foundation's file handles and bundle paths where Android uses stdio. The
 * other half is FileSystemIPhone.cpp. Android compiles nothing from this file.
 */
#if defined(__APPLE__)
#include "../core/IPadFoundation.h"

// The unit's exception tables show operator delete as an inline throw()
// function around the routine at 0xe238, which other units call directly.
void freeMemory(void* memory) __asm__("__ZdlPv");
inline void operator delete(void* memory) throw() { freeMemory(memory); }

#include "FileSystemIPhone.h"

extern "C" int printf(const char*, ...);
extern "C" void* memcpy(void*, const void*, __SIZE_TYPE__);
extern "C" char* strcat(char*, const char*);

FileSystemIPhone::_FileHandle::_FileHandle(const char* path, const char* name, bool write)
{
    NSString* folder = [[NSString alloc] initWithCString:path encoding:NSASCIIStringEncoding];
    NSString* fileName = [[NSString alloc] initWithCString:name encoding:NSASCIIStringEncoding];
    NSString* fullPath = [folder stringByAppendingString:fileName];
    if (write) {
        file = [NSFileHandle fileHandleForUpdatingAtPath:fullPath];
        if (!file) {
            printf("File \"%s\" might not exists... trying to create it.\n  (%s)\n", name, path);
            [[NSFileManager defaultManager] createFileAtPath:fullPath contents:nil attributes:nil];
            file = [NSFileHandle fileHandleForWritingAtPath:fullPath];
            NSLog(@"Path is %s\n", [fullPath cString]);
        }
        readable = true;
        writable = true;
    } else {
        file = [NSFileHandle fileHandleForReadingAtPath:fullPath];
        readable = true;
        writable = write;
    }
    if (!file)
        printf("error opening %s\n  at %s\n", name, path);
}

FileSystemIPhone::_FileHandle::~_FileHandle()
{
    if (file)
        [file closeFile];
}

unsigned long long FileSystemIPhone::_FileHandle::size() const
{
    unsigned long long position = [file offsetInFile];
    [file seekToEndOfFile];
    unsigned long long length = [file offsetInFile];
    [file seekToFileOffset:position];
    return length;
}

bool FileSystemIPhone::_FileHandle::canRead() const { return readable; }
bool FileSystemIPhone::_FileHandle::canWrite() const { return writable; }

unsigned long long FileSystemIPhone::_FileHandle::read(unsigned char* destination, unsigned long long size)
{
    if (!canRead())
        return 0;
    memcpy(destination, [[file readDataOfLength:size] bytes], size);
    return size;
}

unsigned long long FileSystemIPhone::_FileHandle::write(const unsigned char* source, unsigned long long size)
{
    if (!canWrite())
        return 0;
    NSData* data = [NSData dataWithBytes:source length:size];
    [file writeData:data];
    return size;
}

void FileSystemIPhone::_FileHandle::seek(unsigned long long position) { [file seekToFileOffset:position]; }
unsigned long long FileSystemIPhone::_FileHandle::tell() const { return [file offsetInFile]; }

// Whether the first file was modified after the second.
bool FileSystemIPhone::unknown27358(const char* first, const char* second)
{
    NSString* firstPath = [[NSString alloc] initWithCString:first encoding:NSASCIIStringEncoding];
    NSString* secondPath = [[NSString alloc] initWithCString:second encoding:NSASCIIStringEncoding];
    NSDictionary* firstAttributes = [[NSFileManager defaultManager] fileAttributesAtPath:firstPath traverseLink:YES];
    NSDictionary* secondAttributes = [[NSFileManager defaultManager] fileAttributesAtPath:secondPath traverseLink:YES];
    NSDate* firstDate = [firstAttributes objectForKey:NSFileModificationDate];
    NSDate* secondDate = [secondAttributes objectForKey:NSFileModificationDate];
    return [firstDate compare:secondDate] == NSOrderedDescending;
}

void FileSystemIPhone::_getPaths()
{
    NSBundle* bundle = [NSBundle mainBundle];
    NSString* path = [bundle executablePath];
    NSRange slash = [path rangeOfString:@"/" options:NSBackwardsSearch];
    [[path substringToIndex:slash.location + 1] getCString:rootPath maxLength:255 encoding:NSASCIIStringEncoding];
    [[[bundle resourcePath] stringByAppendingString:@"/_packMac/"]
        getCString:resourcesPath maxLength:255 encoding:NSASCIIStringEncoding];
    [[NSSearchPathForDirectoriesInDomains(NSDocumentDirectory, NSUserDomainMask, YES) objectAtIndex:0]
        getCString:saveFilesPath maxLength:255 encoding:NSASCIIStringEncoding];
    strcat(saveFilesPath, "/");
}
#endif
