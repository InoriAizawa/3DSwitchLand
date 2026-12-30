#pragma once

#include "Types.hpp"

// 0x10 bytes, as far as is known
class CLocale
{
public:
    u8 unk0[0x4];
    s32 mCtype; // 4
    u8 unk8[0x4];
    s32* mNumeric; // C
};
