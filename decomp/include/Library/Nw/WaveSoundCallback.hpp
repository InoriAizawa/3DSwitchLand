#pragma once

#include "Types.hpp"

namespace nw { namespace snd { class SoundArchivePlayer; } }
namespace nw { namespace snd { namespace internal { class WaveInfo; } } }
namespace nw { namespace snd { namespace internal { class WaveSoundCallback; } } }
namespace nw { namespace snd { namespace internal { class WaveSoundCallbackInfo; } } }
namespace nw { namespace snd { namespace internal { class WaveSoundNoteInfo; } } }
namespace nw { namespace snd { namespace internal { class WaveSoundParam; } } }

// Looks up a wave sound for its player: how it is played, its note and the wave.
// 0x8 bytes, as far as is known
class nw::snd::internal::WaveSoundCallback
{
public:
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool getWaveSoundData(nw::snd::internal::WaveSoundParam* outParam, nw::snd::internal::WaveSoundNoteInfo* outNoteInfo, nw::snd::internal::WaveInfo* outWaveInfo, nw::snd::internal::WaveSoundCallbackInfo* info); // 0033E358 v08

    nw::snd::SoundArchivePlayer* mSoundArchivePlayer; // 4
};
