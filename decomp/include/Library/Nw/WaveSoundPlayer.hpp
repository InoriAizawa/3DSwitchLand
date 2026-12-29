#pragma once

#include "Library/Nw/BasicSoundPlayer.hpp"
#include "Library/Nw/Channel.hpp"
#include "Library/Nw/DisposeCallback.hpp"
#include "Library/Nw/LinkListNode.hpp"
#include "Library/Nw/SoundThreadPlayerCallback.hpp"
#include "Library/Nw/WaveSoundNoteInfo.hpp"
#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class PlayerHeapDataManager; } } }
namespace nw { namespace snd { namespace internal { class WaveSoundCallback; } } }
namespace nw { namespace snd { namespace internal { namespace driver { class Channel; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class WaveSoundPlayer; } } } }

// Plays a wave sound: one note on one channel.
// 0x9c bytes, as far as is known
class nw::snd::internal::driver::WaveSoundPlayer : public nw::snd::internal::driver::BasicSoundPlayer, public nw::snd::internal::driver::DisposeCallback, public nw::snd::internal::driver::SoundThreadPlayerCallback
{
public:
    WaveSoundPlayer(); // 002C4294
    virtual void initialize(); // 002C3C58 v08
    virtual void finalize(); // 002C4228 v0C
    virtual void start(); // 002C417C v10
    virtual void stop(); // 002C4114 v14
    virtual void pause(bool isPaused); // 002C4140 v18
    virtual void invalidateData(void* start, void* end); // v1C
    virtual void onUpdateFrame(); // v20
    virtual void onShutdown(); // v24
    void updateChannelParam(); // 002C3EEC
    void setPlayerHeapDataManager(nw::snd::internal::PlayerHeapDataManager* playerHeapDataManager); // 002C4104
    static void channelCallback(nw::snd::internal::driver::Channel* channel, s32 status, nw::snd::internal::driver::WaveSoundPlayer* player); // 002C40E8
    bool prepare(void* waveSoundFile, s32 index, s32 startOffsetType, s32 startOffset, nw::snd::internal::WaveSoundCallback* callback, s32 callbackArg, bool isPrepared); // 002C419C
    bool startChannel(nw::snd::internal::WaveSoundCallback* callback, s32 callbackArg); // 002C3CC8

    nw::ut::internal::LinkListNode mCallbackLink; // 50
    bool mIsChannelStarted; // 58
    bool mIsReleasePriorityFix; // 59
    bool mIsPrepared; // 5A
    u8 mChannelPriority; // 5B
    f32 mPanRange; // 5C
    nw::snd::internal::WaveSoundCallback* mCallback; // 60
    s32 mCallbackArg; // 64
    void* mWaveSoundFile; // 68
    s32 mIndex; // 6C
    u8 mStartOffsetType; // 70
    u8 unk71[0x3];
    s32 mStartOffset; // 74
    nw::snd::internal::CurveLfoParam mLfoParam; // 78
    nw::snd::internal::WaveSoundParam mParam; // 88
    nw::snd::internal::driver::Channel* mChannel; // 98
};
