#pragma once

#include "Types.hpp"

namespace al { class Se_14; }
namespace nw { namespace snd { class SoundStartInfo; } }

// 0x4 bytes, as far as is known
class al::Se_14
{
public:
    virtual void sf00_14() = 0; // v00
    virtual void sf04_14() = 0; // v04
    virtual void setStartInfo(nw::snd::SoundStartInfo* startInfo) = 0; // v08
    virtual s32 getPlayerId() = 0; // v0C
    virtual s32 getSeId() = 0; // v10

};
