// The engine's strings: a pointer that knows how to end its string, and buffers of a fixed size. Those with a W hold 16-bit characters.
#pragma once

#include <stdarg.h>

#include "Types.hpp"

extern "C" void* memcpy(void* to, const void* from, size_t size);
extern "C" void* memset(void* to, int value, size_t size);

namespace sead {
class Heap;
}

void* allocFromHeap(u32 size, sead::Heap* heap, s32 alignment);

namespace sead {

class SafeString
{
public:
    enum { cMaximumLength = 0x10000 };                      // with the 0 at the end

    SafeString() : mStringTop("") {}
    SafeString(const char* string) : mStringTop(string) {}
    virtual ~SafeString() {}

    const char* cstr() const
    {
        assureTermination();
        return mStringTop;
    }

    s32 calcLength() const { return calcLength(cstr()); }

    static s32 calcLength(const char* string)
    {
        s32 length = 0;
        while (string[length] != '\0') {
            if (++length >= cMaximumLength) break;
        }
        return length >= cMaximumLength ? 0 : length;
    }

    bool isEqual(const SafeString& other) const
    {
        assureTermination();
        const char* top = cstr();
        if (top == other.cstr()) return true;
        for (s32 i = 0; i < cMaximumLength; i++) {
            if (mStringTop[i] != other.mStringTop[i]) return false;
            if (mStringTop[i] == '\0') return true;
        }
        return false;
    }

    // The same for the first characters only.
    bool isEqual(const SafeString& other, s32 length) const
    {
        assureTermination();
        const char* top = cstr();
        if (top == other.cstr()) return true;
        if (length >= cMaximumLength) length = cMaximumLength - 1;
        for (s32 i = 0; i < length; i++) {
            if (mStringTop[i] == '\0' && other.mStringTop[i] == '\0') return true;
            if (mStringTop[i] == '\0' || other.mStringTop[i] == '\0') return false;
            if (mStringTop[i] != other.mStringTop[i]) return false;
        }
        return true;
    }

    bool include(char character) const
    {
        const char* top = cstr();
        for (s32 i = 0; i < cMaximumLength; i++) {
            if (top[i] == '\0') return false;
            if (top[i] == character) return true;
        }
        return false;
    }

    virtual void assureTermination() const;

    const char* mStringTop; // 4
};

class BufferedSafeString : public SafeString
{
public:
    BufferedSafeString(char* buffer, s32 size) : SafeString(buffer), mBufferSize(size)
    {
        if (size <= 0) {
            mStringTop = NULL;
            mBufferSize = 0;
        } else {
            buffer[size - 1] = '\0';
        }
    }

    char* buffer() const { return const_cast<char*>(mStringTop); }
    s32 bufferSize() const { return mBufferSize; }

    // These return how many characters they copied. A length of -1 is all of the text.
    s32 copy(const SafeString& from, s32 length = -1)
    {
        if (this == &from) return 0;
        buffer()[0] = '\0';
        return copyAt(0, from, length);
    }

    // What lies behind the copied part stays. A place below 0 counts from the end: -1 is right behind what is there already.
    s32 copyAt(s32 at, const SafeString& from, s32 length = -1)
    {
        char* to = buffer();
        s32 end = calcLength();
        if (at < 0) {
            at = end + at + 1;
            if (at < 0) at = 0;
        }
        if (length < 0) length = from.calcLength();
        if (at + length >= mBufferSize) length = mBufferSize - at - 1;
        if (length <= 0) return 0;
        memcpy(to + at, from.cstr(), length);
        if (at + length > end) to[at + length] = '\0';
        return length;
    }

    s32 append(const SafeString& from, s32 length = -1) { return copyAt(-1, from, length); }

    s32 append(char character)
    {
        s32 end = calcLength();
        if (end >= mBufferSize - 1) return 0;
        buffer()[end] = character;
        buffer()[end + 1] = '\0';
        return 1;
    }

    // Leaves that many characters.
    s32 trim(s32 length)
    {
        if (length >= mBufferSize) return calcLength();
        if (length < 0) length = 0;
        buffer()[length] = '\0';
        return length;
    }

    // Takes that many characters away from the end.
    s32 chop(s32 length)
    {
        s32 end = calcLength();
        if (length < 0) return 0;
        if (length > end) length = end;
        buffer()[end - length] = '\0';
        return length;
    }

    s32 format(const char* format, ...);
    s32 formatV(const char* format, va_list args);
    s32 appendWithFormat(const char* format, ...);

    virtual void assureTermination() const;

    s32 mBufferSize; // 8
};

template <s32 N>
class FixedSafeStringBase : public BufferedSafeString
{
public:
    FixedSafeStringBase() : BufferedSafeString(mBuffer, N) { mBuffer[0] = '\0'; }

    char mBuffer[N]; // C
};

template <s32 N>
class FixedSafeString : public BufferedSafeString
{
public:
    FixedSafeString() : BufferedSafeString(mBuffer, N) { mBuffer[0] = '\0'; }
    FixedSafeString(const SafeString& from) : BufferedSafeString(mBuffer, N) { copy(from); }

    FixedSafeString& operator=(const SafeString& from)
    {
        copy(from);
        return *this;
    }

    char mBuffer[N]; // C
};

// One that begins with a text made by printf's rules.
template <s32 N>
class FormatFixedSafeString : public FixedSafeStringBase<N>
{
public:
    FormatFixedSafeString() {}
    FormatFixedSafeString(const char* format, ...)
    {
        va_list args;
        va_start(args, format);
        this->formatV(format, args);
        va_end(args);
    }
};

// One with a buffer from the heap, which nobody gives back.
class HeapSafeString : public BufferedSafeString
{
public:
    HeapSafeString(s32 size) : BufferedSafeString(allocBuffer(size), size) { buffer()[0] = '\0'; }
    HeapSafeString(const SafeString& from) : BufferedSafeString(allocBuffer(from.calcLength() + 1), from.calcLength() + 1) { copy(from); }

    static char* allocBuffer(s32 size)
    {
        void* buffer = allocFromHeap(size, NULL, 4);
        return buffer != NULL ? (char*)memset(buffer, 0, size) : NULL;
    }
};

class WSafeString
{
public:
    enum { cMaximumLength = 0x10000 };                      // with the 0 at the end

    WSafeString() {}
    WSafeString(const char16* string) : mStringTop(string) {}
    virtual ~WSafeString() {}

    const char16* cstr() const
    {
        assureTermination();
        return mStringTop;
    }

    s32 calcLength() const { return calcLength(cstr()); }

    static s32 calcLength(const char16* string)
    {
        s32 length = 0;
        while (string[length] != 0) {
            if (++length >= cMaximumLength) break;
        }
        return length >= cMaximumLength ? 0 : length;
    }

    bool include(char16 character) const
    {
        const char16* top = cstr();
        for (s32 i = 0; i < cMaximumLength; i++) {
            if (top[i] == 0) return false;
            if (top[i] == character) return true;
        }
        return false;
    }

    virtual void assureTermination() const;

    const char16* mStringTop; // 4
};

class WBufferedSafeString : public WSafeString
{
public:
    WBufferedSafeString(char16* buffer, s32 size) : WSafeString(buffer), mBufferSize(size) { buffer[size - 1] = 0; }

    char16* buffer() const { return const_cast<char16*>(mStringTop); }
    s32 bufferSize() const { return mBufferSize; }

    s32 copy(const WSafeString& from, s32 length = -1)
    {
        if (this == &from) return 0;
        buffer()[0] = 0;
        return copyAt(0, from, length);
    }

    s32 copyAt(s32 at, const WSafeString& from, s32 length = -1)
    {
        char16* to = buffer();
        s32 end = calcLength();
        if (at < 0) {
            at = end + at + 1;
            if (at < 0) at = 0;
        }
        if (length < 0) length = from.calcLength();
        if (at + length >= mBufferSize) length = mBufferSize - at - 1;
        if (length <= 0) return 0;
        memcpy(to + at, from.cstr(), length * sizeof(char16));
        if (at + length > end) to[at + length] = 0;
        return length;
    }

    s32 append(const WSafeString& from, s32 length = -1) { return copyAt(-1, from, length); }

    s32 format(const char16* format, ...);
    s32 formatV(const char16* format, va_list args);

    virtual void assureTermination() const;

    s32 mBufferSize; // 8
};

template <s32 N>
class WFixedSafeStringBase : public WBufferedSafeString
{
public:
    WFixedSafeStringBase() : WBufferedSafeString(mBuffer, N) { mBuffer[0] = 0; }

    char16 mBuffer[N]; // C
};

template <s32 N>
class WFixedSafeString : public WBufferedSafeString
{
public:
    WFixedSafeString() : WBufferedSafeString(mBuffer, N) { mBuffer[0] = 0; }

    char16 mBuffer[N]; // C
};

template <s32 N>
class WFormatFixedSafeString : public WFixedSafeStringBase<N>
{
public:
    WFormatFixedSafeString() {}
    WFormatFixedSafeString(const char16* format, ...)
    {
        va_list args;
        va_start(args, format);
        this->formatV(format, args);
        va_end(args);
    }
};

} // namespace sead
