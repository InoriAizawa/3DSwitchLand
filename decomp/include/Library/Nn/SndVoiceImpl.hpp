#pragma once

#include "Library/Nn/BiquadFilterCoefs.hpp"
#include "Library/Nn/LowPassFilterCoefs.hpp"
#include "Library/Nn/SndDspInterfaceSharedMemory.hpp"
#include "Library/Nn/SndVoiceMix.hpp"
#include "Library/Nn/SndVoiceState.hpp"
#include "Types.hpp"

namespace nn { namespace snd { class VoiceImpl; } }
namespace nn { namespace snd { class WaveBuffer; } }
namespace nn { namespace srv { class NotificationHandlerLink; } }
namespace nn { namespace srv { class NotificationHandlerList; } }

// The driver's side of a voice: what is sent to the DSP. mDirtyFlags: 1 mix, 2 rate, 4 filters in use, 8 low-pass, 10 biquad, 20 interpolation, 8000 sync count. mFormat: bits 0-1 channels, 2-3 sample format, 4 front bypass.
// 0x7c bytes, as far as is known
class nn::snd::VoiceImpl
{
public:
    VoiceImpl(s32 id); // 001FB37C
    void initialize(); // 001FA708
    void sendMix(); // 001FA8B0
    void sendSyncCount(); // 001FA990
    void resendParameter(); // 001FA9CC
    void sendParameter(); // 001FA9D8
    void clearWaveBuffers(); // 001FB154
    void sendWaveBuffersIfPlaying(); // 001FB1F8
    void start(); // 001FB274
    void setState(SndVoiceState state); // 001FB2F0
    void sendWaveBuffers(); // 001FAE84
    void setLowPassFilterCoefs(nn::snd::LowPassFilterCoefs* coefs); // 001FB20C
    void setPitch(f32 pitch); // 001FB29C
    void setFilterFlags(u8 filterFlags); // 001FAE3C

    s32 mId; // 0
    s16 mSyncCount; // 4
    u16 mNextBufferId; // 6
    s32 mPlayPosition; // 8
    bool mIsPlaying; // C
    SndVoiceState mState; // D
    u8 mInterpolationType; // E
    u8 mFilterFlags; // F
    nn::snd::LowPassFilterCoefs mLowPassCoefs; // 10
    nn::snd::BiquadFilterCoefs mBiquadCoefs; // 14
    u16 mFormat; // 1E
    s32 mSampleRate; // 20
    f32 mPitch; // 24
    s32 mDspCycles; // 28
    nn::snd::WaveBuffer* mFirstBuffer; // 2C
    s32 mQueuedNum; // 30
    s32 mQueueIndex; // 34
    nn::snd::MixParam mMix; // 38
    f32 mVolume; // 68
    u16 mDirtyFlags; // 6C
    bool mUsesAdpcmContext; // 6E
    bool mIsBufferCanceled; // 6F
    nn::os::CriticalSection mLock; // 70
};

// Where a handler hangs in the ring of all handlers.
// 0x8 bytes, as far as is known
class nn::srv::NotificationHandlerLink
{
public:
    nn::srv::NotificationHandlerLink* mPrev; // 0
    nn::srv::NotificationHandlerLink* mNext; // 4
};

// 0x4 bytes, as far as is known
class nn::srv::NotificationHandlerList
{
public:
    void clear(); // 001FB4D4

    nn::srv::NotificationHandlerLink* mFirst; // 0
};

void func_001FB410(); // 001FB410
namespace nn { namespace srv { void unregisterNotificationHandler(u32 notificationId); } } // 001FB414
