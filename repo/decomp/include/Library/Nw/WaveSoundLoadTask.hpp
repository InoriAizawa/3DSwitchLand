#pragma once

#include "Library/Nw/SoundArchiveLoaderInit.hpp"
#include "Library/Nw/TaskManagerExecute.hpp"
#include "Library/Sound/AudioEffect.hpp"
#include "Types.hpp"

struct S_C_003D90A0_18;
namespace nw { namespace snd { class SoundArchive; } }
namespace nw { namespace snd { class SoundDataManager; } }
namespace nw { namespace snd { namespace internal { class PlayerHeap; } } }
namespace nw { namespace snd { namespace internal { class PlayerHeapDataManager; } } }
namespace nw { namespace snd { namespace internal { class WaveSound; } } }
namespace nw { namespace snd { namespace internal { class WaveSoundLoadTask; } } }

// 0x218 bytes, as far as is known
struct S_C_003D90A0_18
{
    u8 unk0[0xc];
    nw::snd::internal::SoundArchiveLoader unkC; // C
};

// 0x3c bytes, as far as is known
class nw::snd::internal::WaveSoundLoadTask : public nw::snd::internal::Task
{
public:
    virtual void execute(); // 002C8D10 v08

    nw::snd::internal::PlayerHeapDataManager* mPlayerHeapDataManager; // 18
    nw::snd::internal::PlayerHeap* mPlayerHeap; // 1C
    void* mCallback; // 20
    nw::snd::internal::WaveSound* mCallbackArg; // 24
    nw::snd::SoundDataManager* mSoundDataManager; // 28
    nw::snd::SoundArchive* mSoundArchive; // 2C
    nw::snd::internal::LoadItemInfo mWaveSoundData; // 30
    s32 mIndex; // 38
};
