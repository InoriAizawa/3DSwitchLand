#pragma once

#include "Types.hpp"

namespace nw { namespace snd { class SoundHandle; } }
namespace nw { namespace snd { namespace internal { class BasicSound; } } }

// 0x4 bytes, as far as is known
class nw::snd::SoundHandle
{
public:
    void stop(s32 fadeFrames); // 0024C89C
    void detachSound(); // 0024C8B8
    bool isAttachedSound(); // 0023F934
    void setVolume(s32 fadeFrames, f32 volume); // 0024C880
    void setPitch(f32 pitch); // 002DA368
    void attachSound(nw::snd::internal::BasicSound* sound); // 002B9E2C
    void attachSoundAsTempHandle(nw::snd::internal::BasicSound* sound); // 002B9E58
    void clearAmbientArgUpdateCallback(); // 002BAA20

    nw::snd::internal::BasicSound* mSound; // 0
};
