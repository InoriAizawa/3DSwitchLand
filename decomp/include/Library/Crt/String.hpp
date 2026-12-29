#pragma once

#include "Raw.hpp"
#include "Types.hpp"

class PrintfState;
struct S_0010C5A8;
struct S_0010C654;
namespace nn { class Handle; }

// 0x4 bytes, as far as is known
struct S_0010C5A8
{
    s32 unk0; // 0
};

// 0x100 bytes, as far as is known
struct S_0010C654
{
    u8 unk0; // 0
    u8 unk1[0xfe];
    u8 unkFF; // FF
};

namespace nn { namespace svc { s32 DuplicateHandle(nn::Handle* a1, nn::Handle a2); } } // 0010C5A8
void _printf_wide_string(PrintfState* state, const char16* text, u32 length); // 0010C5C0
void strncat(const char* dst, const char* src, s32 num); // 0010C654
const char* strstr(const char* text, const char* part); // 0010C690
void strcpy(void* dst, const char* src); // 0010C6D4
