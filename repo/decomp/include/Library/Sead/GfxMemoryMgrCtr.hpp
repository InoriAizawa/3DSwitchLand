#pragma once

#include "Types.hpp"

struct S_003E23EC_0;
namespace sead { class GfxMemoryMgrCtr; }

// 0x8 bytes, as far as is known
class sead::GfxMemoryMgrCtr
{
public:
    S_003E23EC_0* unk0; // 0
    bool mIsInitializing; // 4
    u8 unk5[0x3];
};
