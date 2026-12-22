#ifndef WCH_CORE_NATIVE_STDIO_H
#define WCH_CORE_NATIVE_STDIO_H

struct NativeFile;

extern "C" {
    NativeFile* fopen(const char* name, const char* mode);
    int fclose(NativeFile* file);
    int fprintf(NativeFile* file, const char* format, ...);
    int puts(const char* text);
    int printf(const char* format, ...);
    int sprintf(char* destination, const char* format, ...);
    int vprintf(const char* format, __builtin_va_list arguments);
    char* strstr(const char* text, const char* needle);
    char* strchr(const char* text, int character);
    int atoi(const char* text);
    void* memcpy(void* destination, const void* source, __SIZE_TYPE__ size);
    char* strcpy(char* destination, const char* source);
    __SIZE_TYPE__ strlen(const char* text);
    int fseek(NativeFile* file, long offset, int origin);
    long ftell(NativeFile* file);
    __SIZE_TYPE__ fread(void* destination, __SIZE_TYPE__ size, __SIZE_TYPE__ count, NativeFile* file);
    __SIZE_TYPE__ fwrite(const void* source, __SIZE_TYPE__ size, __SIZE_TYPE__ count, NativeFile* file);
    void* memset(void* destination, int value, __SIZE_TYPE__ size);
    int remove(const char* name);
}

#endif
