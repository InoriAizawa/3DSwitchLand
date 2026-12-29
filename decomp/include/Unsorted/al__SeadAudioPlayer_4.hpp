#pragma once

#include "Types.hpp"

namespace al { class SeadAudioPlayer_4; }

// 0x4 bytes, as far as is known
class al::SeadAudioPlayer_4
{
public:
    virtual void sf00_4() = 0; // v00
    virtual void sf04_4() = 0; // v04
    virtual s32 saveHeapState() = 0; // v08
    virtual void loadHeapState(s32 level) = 0; // v0C
    virtual s32 getHeapLevel() = 0; // v10

};
