#pragma once

#include "Library/Nw/BasicSound.hpp"
#include "Library/Nw/Channel.hpp"
#include "Library/Nw/StreamSoundPlayer.hpp"
#include "Types.hpp"

namespace nw { namespace snd { class SoundArchive; } }
namespace nw { namespace snd { class StreamSoundHandle; } }
namespace nw { namespace snd { namespace internal { class SoundInstanceManager; } } }
namespace nw { namespace snd { namespace internal { class StreamSound; } } }
namespace nw { namespace snd { namespace internal { namespace driver { class BasicSoundPlayer; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class StreamBufferPool; } } } }
namespace nw { namespace ut { namespace internal { class RuntimeTypeInfo; } } }

// 0x22f0 bytes, as far as is known
class nw::snd::internal::StreamSound : public nw::snd::internal::BasicSound
{
public:
    StreamSound(nw::snd::internal::SoundInstanceManager* instanceManager); // 002BE8E0
    virtual nw::ut::internal::RuntimeTypeInfo* getRuntimeTypeInfo(); // 0033E4B4 v00
    virtual void initialize(); // 002BE3F8 v0C
    virtual void finalize(); // 002BE878 v10
    virtual bool isPrepared(); // 0033E49C v14
    virtual bool isAttachedTempSpecialHandle(); // 002BE790 v18
    virtual void detachTempSpecialHandle(); // 00244B78 v1C
    virtual nw::snd::internal::driver::BasicSoundPlayer* getBasicSoundPlayer(); // 002BE788 v20
    virtual void onUpdatePlayerPriority(); // 002BE6F8 v24
    virtual void updateMoveValue(); // 002BE640 v28
    virtual void updateParam(); // 002BE4A8 v2C
    s32 getPlaySamplePosition(); // 003406B0
    void setTrackVolume(u32 trackFlags, s32 fadeFrames, f32 volume); // 002BE57C
    void setup(nw::snd::internal::driver::StreamBufferPool* bufferPool, s32 allocChannelCount, u32 allocTrackFlags); // 002BE7A4
    void prepare(s32 startOffsetType, s32 startOffset, nw::snd::SoundArchive* archive, s32 fileId); // 002BE804

    nw::snd::internal::driver::StreamSoundPlayer mPlayer; // F4
    nw::snd::StreamSoundHandle* mStreamSoundHandle; // 20A0
    nw::snd::internal::SoundInstanceManager* mInstanceManager; // 20A4
    nw::snd::internal::MoveValue mTrackVolumes[4]; // 20A8
    u8 unk20E8[0x4];
    u8 mFileStreamBuffer[512]; // 20EC
    u16 mAllocateTrackFlags; // 22EC
    bool mIsInitialized; // 22EE
    u8 unk22EF[0x1];
};
