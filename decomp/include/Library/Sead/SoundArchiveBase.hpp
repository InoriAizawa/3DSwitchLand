#pragma once

#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

namespace sead { class SoundArchive; }

// 0x8 bytes, as far as is known
class sead::SoundArchive
{
public:
    SEAD_RTTI_BASE(sead::SoundArchive);
    virtual ~SoundArchive() {} // v04
    virtual bool open(const char* path) { return false; } // pure in the game, v0C
    virtual s32 vf10() { return 0; } // pure in the game, v10

    u8 mType; // 4
    u8 unk5[0x3];
};
