#pragma once

#include "Library/Nw/BasicSound.hpp"
#include "Library/Nw/PlayerHeapDataManager.hpp"
#include "Library/Nw/SequenceSoundLoadTask.hpp"
#include "Library/Nw/SequenceSoundPlayerControl.hpp"
#include "Library/Nw/WaveArchiveInfo.hpp"
#include "Types.hpp"

namespace nw { namespace snd { class SequenceSoundHandle; } }
namespace nw { namespace snd { namespace internal { class LoadItemInfo; } } }
namespace nw { namespace snd { namespace internal { class SequenceNoteOnCallback; } } }
namespace nw { namespace snd { namespace internal { class SequenceSound; } } }
namespace nw { namespace snd { namespace internal { class SoundInstanceManager; } } }
namespace nw { namespace snd { namespace internal { namespace driver { class BasicSoundPlayer; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class MmlSequenceTrackAllocator; } } } }
namespace nw { namespace ut { namespace internal { class RuntimeTypeInfo; } } }

// 0x4c4 bytes, as far as is known
class nw::snd::internal::SequenceSound : public nw::snd::internal::BasicSound
{
public:
    SequenceSound(nw::snd::internal::SoundInstanceManager* instanceManager); // 002BFE14
    virtual nw::ut::internal::RuntimeTypeInfo* getRuntimeTypeInfo(); // 0033E520 v00
    virtual void initialize(); // 002BF56C v0C
    virtual void finalize(); // 002BFD84 v10
    virtual bool isPrepared(); // 0033E4C0 v14
    virtual bool isAttachedTempSpecialHandle(); // 002BFAB0 v18
    virtual void detachTempSpecialHandle(); // 00242D18 v1C
    virtual nw::snd::internal::driver::BasicSoundPlayer* getBasicSoundPlayer(); // 002BFAA8 v20
    virtual void onUpdatePlayerPriority(); // 002BFA20 v24
    void setTempoRatio(f32 ratio); // 002BF74C
    void writeVariable(s32 varNo, s32 value); // 002BF79C
    void writeTrackVariable(s32 trackNo, s32 varNo, s32 value); // 002BF834
    bool readTrackVariable(s32 trackNo, s32 varNo, s16* value); // 0033E4D8
    s32 getTick(); // 0033E52C
    void setChannelPriority(s32 priority); // 002BF7EC
    void setReleasePriorityFix(bool isFix); // 002BF9D8
    void setUserProcCallback(s32 callback, s32 arg); // 002BFC10
    void setup(nw::snd::internal::driver::MmlSequenceTrackAllocator* trackAllocator, u32 allocTracks, nw::snd::internal::SequenceNoteOnCallback* callback); // 002BFC60
    bool registerDataLoadTask(nw::snd::internal::SequenceSoundLoadInfo* loadInfo, nw::snd::internal::driver::SequenceSoundStartInfo* startInfo); // 002BF8CC
    static void onDataLoaded(bool isLoaded, nw::snd::internal::LoadItemInfo* sequenceData, nw::snd::internal::LoadItemInfo* banks, nw::snd::internal::SequenceSound* sound); // 002BFAC0
    void prepare(void* sequenceData, nw::snd::internal::driver::SequenceSoundStartInfo* startInfo, nw::snd::internal::LoadItemInfo* banks, bool isPrepared); // 002BFCB8
    static void writeGlobalVariable(s32 varNo, s32 value); // 002BF88C

    nw::snd::internal::driver::SequenceSoundPlayer mPlayer; // F4
    nw::snd::SequenceSoundHandle* mSequenceSoundHandle; // 1F0
    nw::snd::internal::SoundInstanceManager* mInstanceManager; // 1F4
    nw::snd::internal::driver::SequenceSoundStartInfo mStartInfo; // 1F8
    nw::snd::internal::SequenceSoundLoadTask mLoadTask; // 204
    nw::snd::internal::PlayerHeapDataManager mPlayerHeapDataManager; // 25C
    bool mIsLoading; // 4C0
    bool mIsInitialized; // 4C1
    u8 unk4C2[0x2];
};
