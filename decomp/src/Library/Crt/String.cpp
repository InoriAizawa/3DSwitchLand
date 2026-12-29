#include "Library/Crt/String.hpp"

#include "Library/Crt/Printf.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/PrintfFlag.hpp"
#include "Raw.hpp"
#include "System/Application.hpp"
#include "Types.hpp"

s32 nn::svc::DuplicateHandle(nn::Handle* a1, nn::Handle a2)
{
    s32 v2;
    s32 v = ::svc<0x27, 0x2>(v2, a2.mValue);
    a1->mValue = v2;
    return v;
}

void _printf_wide_string(PrintfState* state, const char16* text, u32 length)
{
    u32 size = 1;
    if (length != 1) {                                                   // one is a character of %lc, which may be 0
        if (state->mFlags & cPrintfFlag_Precision) length = state->mPrecision;
        for (size = 0; size < length && text[size] != 0;) ++size;
    }
    state->mWidth -= size;
    state->mLetterNum += size;
    _printf_pre_padding(state);
    for (const char16* end = text + size; text < end;) state->put(*text++);
    _printf_post_padding(state);
}

void strncat(const char* dst, const char* src, s32 num)
{
    char letter;
    const char* end = &dst[-1];
    do {
        letter = end[1];
        end = &end[1];
    } while (letter != 0);
    for (;;) {
        num--;
        if (num == -1) break;
        char copiedLetter = *src;
        src = &src[1];
        *((char*)end) = copiedLetter;
        end = &end[1];
        if (copiedLetter == 0) return;
    }
    *((char*)end) = 0;
}

const char* strstr(const char* text, const char* part)
{
    char p22;
    char p32;
    const char* start = text;
    for (;;) {
        const char* partLetter = part;
        const char* textLetter = start;
        do {
            p22 = *partLetter;
            partLetter = &partLetter[1];
            p32 = *textLetter;
            textLetter = &textLetter[1];
        } while (p32 != 0 && p32 == p22);
        if (p22 == 0) return start;
        if (p32 == 0) break;
        start = &start[1];
    }
    return (const char*)p32;
}

// Copies four letters at a time where it can.
void strcpy(void* dst, const char* src)
{
    s32 r12;
    s32 v4;
    s32 zeroBytes;
    s32 word;
    void* dstLetter = dst;
    s32 misalignment = ((s32)dst | (s32)src) & 3;
    if (misalignment == 0) r12 = 0x1010101;
    if (misalignment != 0) {
        for (;;) {
            char src2 = *src;
            const char* nextSrc = &src[1];
            field<u8>(dstLetter, 0x0) = src2;
            s32 nextDst = (s32)((u8*)dstLetter + 0x1);
            if (src2 == 0) break;
            char p22 = *nextSrc;
            src = &nextSrc[1];
            field<u8>(nextDst, 0x0) = p22;
            dstLetter = (void*)(nextDst + 1);
            if (p22 == 0) return;
        }
        return;
    }
    for (;;) {
        word = field<s32>(src, 0x0);
        src = &src[4];
        zeroBytes = word - r12 & ~word & r12 << 7;
        v4 = (u32)r12 >> 0x19 & 1;
        if (zeroBytes != 0) break;
        field<s32>(dstLetter, 0x0) = word;
        dstLetter = (u8*)dstLetter + 0x4;
    }
    for (;;) {
        v4 = (v4 != 0);
        zeroBytes = (u8)word;
        field<u8>(dstLetter, 0x0) = word;
        dstLetter = (u8*)dstLetter + 0x1;
        if (zeroBytes == 0) break;
        word = (u32)word >> 8;
    }
}
