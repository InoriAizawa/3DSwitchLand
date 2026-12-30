#pragma once

#include "Types.hpp"

namespace nw { namespace snd { class SoundPlayer; } }
namespace sead { class SoundPlayerHandle; }

// 0x8 bytes, as far as is known
class sead::SoundPlayerHandle
{
public:
    SoundPlayerHandle(); // 00258710
    SoundPlayerHandle(nw::snd::SoundPlayer* soundPlayer, s32 playerId); // 001E2D90
    void stopAllSound(s32 fadeFrames); // 002429D4
    void setBiquadFilter(s32 type, f32 value); // 002B9E84

    nw::snd::SoundPlayer* mSoundPlayer; // 0
    s32 mPlayerId; // 4
};
