#pragma once

#include "Raw.hpp"
#include "Types.hpp"

struct S_0028AA50;
namespace al { class SoundUserInfo; }

// 0x8 bytes, as far as is known
struct S_0028AA50
{
    u8 unk0[0x4];
    const char* unk4; // 4
};

namespace al { s32 compareSoundUserInfoName(al::SoundUserInfo* userInfo, const char* name); } // 0028AA50
s32 strcmp(const char* a, const char* b); // 0028AA58
void* malloc(u32 size); // 0028AB14
u64 __aeabi_uldivmod(u32 dividendLow, u32 dividendHigh, u32 divisorLow, u32 divisorHigh); // 0028AB6C
