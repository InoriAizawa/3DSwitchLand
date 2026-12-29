#pragma once

#include "Library/Nw/SoundArchiveLoaderInit.hpp"
#include "Library/Nw/TaskManagerExecute.hpp"
#include "Library/Sound/AudioEffect.hpp"
#include "Types.hpp"

struct S_C_003D8DAC_18;
namespace nw { namespace snd { class SoundArchive; } }
namespace nw { namespace snd { class SoundDataManager; } }
namespace nw { namespace snd { namespace internal { class PlayerHeap; } } }
namespace nw { namespace snd { namespace internal { class PlayerHeapDataManager; } } }
namespace nw { namespace snd { namespace internal { class SequenceSound; } } }
namespace nw { namespace snd { namespace internal { class SequenceSoundLoadTask; } } }

// 0x218 bytes, as far as is known
struct S_C_003D8DAC_18
{
    u8 unk0[0xc];
    nw::snd::internal::SoundArchiveLoader unkC; // C
};

// 0x58 bytes, as far as is known
class nw::snd::internal::SequenceSoundLoadTask : public nw::snd::internal::Task
{
public:
    virtual void execute(); // 002BF594 v08

    nw::snd::internal::PlayerHeapDataManager* mPlayerHeapDataManager; // 18
    nw::snd::internal::PlayerHeap* mPlayerHeap; // 1C
    void* mCallback; // 20
    nw::snd::internal::SequenceSound* mCallbackArg; // 24
    nw::snd::SoundDataManager* mSoundDataManager; // 28
    nw::snd::SoundArchive* mSoundArchive; // 2C
    nw::snd::internal::LoadItemInfo mSequenceData; // 30
    nw::snd::internal::LoadItemInfo mBanks[4]; // 38
};
