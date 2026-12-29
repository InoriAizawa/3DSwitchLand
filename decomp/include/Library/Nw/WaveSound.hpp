#pragma once

#include "Library/Nw/BasicSound.hpp"
#include "Library/Nw/PlayerHeapDataManager.hpp"
#include "Library/Nw/WaveArchiveInfo.hpp"
#include "Library/Nw/WaveSoundLoadTask.hpp"
#include "Library/Nw/WaveSoundPlayer.hpp"
#include "Types.hpp"

struct S_002C9124_4;
namespace nw { namespace snd { namespace internal { class LoadItemInfo; } } }
namespace nw { namespace snd { namespace internal { class SoundInstanceManager; } } }
namespace nw { namespace snd { namespace internal { class WaveSound; } } }
namespace nw { namespace snd { namespace internal { namespace driver { class BasicSoundPlayer; } } } }
namespace nw { namespace ut { namespace internal { class RuntimeTypeInfo; } } }

// 0x4 bytes, as far as is known
struct S_002C9124_4
{
    S_002C9124_4* unk0; // 0
};

// 0x450 bytes, as far as is known
class nw::snd::internal::WaveSound : public nw::snd::internal::BasicSound
{
public:
    WaveSound(nw::snd::internal::SoundInstanceManager* a1); // 002C9124
    virtual nw::ut::internal::RuntimeTypeInfo* getRuntimeTypeInfo(); // 00341EC8 v00
    virtual void initialize(); // 002C8CEC v0C
    virtual void finalize(); // 002C9094 v10
    virtual bool isPrepared(); // 00341EB0 v14
    virtual bool isAttachedTempSpecialHandle(); // 002C9008 v18
    virtual void detachTempSpecialHandle(); // 002C8FFC v1C
    virtual nw::snd::internal::driver::BasicSoundPlayer* getBasicSoundPlayer(); // 002C9000 v20
    virtual void onUpdatePlayerPriority(); // 002C8F74 v24
    void setChannelPriority(s32 priority); // 002C8E0C
    void setReleasePriorityFix(bool isFix); // 002C8F2C
    bool registerDataLoadTask(nw::snd::internal::WaveSoundLoadInfo* loadInfo, nw::snd::internal::driver::WaveSoundStartInfo* startInfo); // 002C8E54
    static void onDataLoaded(bool isLoaded, nw::snd::internal::LoadItemInfo* waveSoundData, nw::snd::internal::WaveSound* sound); // 0022AFE4
    void prepare(void* waveSoundData, nw::snd::internal::driver::WaveSoundStartInfo* startInfo, bool isPrepared); // 002C9018

    nw::snd::internal::driver::WaveSoundPlayer mPlayer; // F4
    void* mTempSpecialHandle; // 190
    nw::snd::internal::SoundInstanceManager* mInstanceManager; // 194
    nw::snd::internal::WaveSoundLoadTask mLoadTask; // 198
    nw::snd::internal::PlayerHeapDataManager mPlayerHeapDataManager; // 1D4
    nw::snd::internal::driver::WaveSoundStartInfo mStartInfo; // 438
    bool mIsLoading; // 44C
    bool mIsInitialized; // 44D
    u8 unk44E[0x2];
};

extern nw::ut::internal::RuntimeTypeInfo sWaveSoundTypeInfo;
