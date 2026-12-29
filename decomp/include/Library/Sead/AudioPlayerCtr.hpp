#pragma once

#include "Library/Sead/AudioPlayer.hpp"
#include "Types.hpp"

namespace nw { namespace snd { class SequenceSoundInfo; } }
namespace sead { class AudioDataMgr; }
namespace sead { class AudioPlayerCtr; }
namespace sead { class SoundHeap; }

// The audio player of the 3DS, on top of nw::snd.
// 0xc4 bytes
class sead::AudioPlayerCtr : public sead::AudioPlayer
{
public:
    AudioPlayerCtr(); // 001E22D0
    virtual s32 vf34() { return 0; } // never called: not in the game, v34
    virtual void loadData(u32 itemId, u32 loadFlag); // 001E22B8 v38
    virtual s32 vf3C() { return 0; } // never called: not in the game, v3C
    virtual void readSoundInfo(nw::snd::SequenceSoundInfo* info, u32 soundId); // 00336A4C v40
    virtual s32 vf44() { return 0; } // never called: not in the game, v44
    virtual s32 vf48() { return 0; } // never called: not in the game, v48

    s32 unkC0; // C0
};

namespace sead { s32 loadAudioData(sead::AudioDataMgr* dataMgr, u32 itemId, u32 loadFlag, s32 a4, sead::SoundHeap* heap); } // 002E0918
