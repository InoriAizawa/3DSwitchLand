#pragma once

#include "Types.hpp"

namespace al { class SeDirector; }
namespace al { class SoundPlayerList; }
namespace al { class SoundVolumeControl; }
namespace sead { class AudioPlayer; }

// Can pause all sound effects but those of one player.
// 0x10 bytes
class al::SeDirector
{
public:
    SeDirector(); // 001E2BC4
    virtual void init(sead::AudioPlayer* audioPlayer, s32 exceptPlayerId); // 001E2ACC v00
    virtual void update(); // 001C9E38 v04
    void holdPause(s32 pauseFadeFrames, s32 resumeFadeFrames); // 001C9EC0

    al::SoundVolumeControl* mVolumeControl; // 4
    al::SoundVolumeControl* mPauseVolumeControl; // 8
    al::SoundPlayerList* mPlayerList; // C
};
