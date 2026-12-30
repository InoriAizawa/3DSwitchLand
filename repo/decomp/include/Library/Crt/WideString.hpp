#pragma once

#include "Types.hpp"
#include <stdarg.h>

class PrintfState;
struct S_0010CA24_10;
struct S_0010CAB0;
struct S_0010CAC0;
class WidePrintBuffer;
namespace nw { namespace ut { namespace internal { class LinkListImpl; } } }

// 0x8 bytes, as far as is known
struct S_0010CAB0
{
    S_0010CAB0(); // 0010CAB0

    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_0010CAC0
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
class WidePrintBuffer
{
public:
    const char16* mPosition; // 0
    const char16* mEnd; // 4
};

// 0x4 bytes, as far as is known
struct S_0010CA24_10
{
    u16 unk0; // 0
    u8 unk2[0x2];
};

s32* getErrnoAddress(); // 0010C924
void _printf_mbs_to_wide(PrintfState* state, const char* text, s32 length); // 0010C930
s32 readWideFormatLetter(PrintfState* state); // 0010CA24
s32 vwprintfToBuffer(const char16* format, WidePrintBuffer* output, va_list args, void* putLetter); // 0010CA38
void putWideLetter(s32 letter, WidePrintBuffer* buffer); // 0010CA78
const char16* wmemcpy(const char16* dst, const char16* src, s32 num); // 0010CA90
void func_0010CAA4(s32* a0); // 0010CAA4
void func_0010CAC0(S_0010CAC0* a0); // 0010CAC0
void func_0010CAD0(); // 0010CAD0
void constructDirectoryEntries(); // 0010CAEC

extern nw::ut::internal::LinkListImpl sPriorityLists[128];
