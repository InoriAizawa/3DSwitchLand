#pragma once

#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace al { class SoundEmitter; }
namespace sead { class SoundHandle; }

// Slot 14 forgets the last position, so that a jump there is not heard as speed.
// 0xc bytes, as far as is known
class al::SoundEmitter
{
public:
    SoundEmitter(const sead::SafeString& name); // 001BF658
    virtual void init() = 0; // v00
    virtual void update() = 0; // v04
    virtual bool startSound(sead::SoundHandle* handle, u32 soundId, void* startInfo) = 0; // v08
    virtual s32 vf0C() = 0; // v0C
    virtual s32 getPriority() = 0; // v10
    virtual void resetPosition() = 0; // v14

    sead::SafeString mName; // 4
};
