#pragma once

#include "Library/Sound/SoundEmitter.hpp"
#include "Types.hpp"

namespace al { class SoundEmitterAmbient; }
namespace nw { namespace snd { class SoundActor; } }
namespace sead { class AudioActor; }
namespace sead { class AudioPlayer; }
namespace sead { class SoundHandle; }

// A sound without a place, that is as loud everywhere.
// 0x10 bytes
class al::SoundEmitterAmbient : public al::SoundEmitter
{
public:
    SoundEmitterAmbient(); // 001DA2DC
    virtual void init(); // 001DA2D4 v00
    virtual void update(); // 001DA2D8 v04
    virtual bool startSound(sead::SoundHandle* handle, u32 soundId, void* startInfo); // 001E6E04 v08
    virtual s32 getPriority(); // 00334824 v10
    virtual void resetPosition(); // 001DA2D0 v14
    virtual s32 vf0C() { return 0; } // never called: not in the game, v0C

    sead::AudioActor* unkC; // C
};

namespace al { void initSoundActor(nw::snd::SoundActor* actor, sead::AudioPlayer* audioPlayer); } // 002B9B3C

extern s32 data_003A2A88;
