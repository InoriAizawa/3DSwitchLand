#pragma once

#include "System/Heap.hpp"
#include "Types.hpp"

struct S_0022B0C4;
struct S_003927E0;
class SoundSystem;
namespace al { class AudioEffect; }
namespace al { class AudioEffectAreaChecker; }
namespace nn { namespace snd { class AuxBusData; } }
namespace nn { namespace snd { class DelayParam; } }
namespace nn { namespace snd { class ReverbFilterSize; } }
namespace nn { namespace snd { class ReverbParam; } }
namespace nn { namespace snd { class SoftwareDelay; } }
namespace nn { namespace snd { class SoftwareReverb; } }
namespace nw { namespace snd { namespace internal { class LoadItemInfo; } } }

// For the delay that the program calculates itself, not the DSP.
// 0x10 bytes, as far as is known
class nn::snd::DelayParam
{
public:
    s32 mDelayTime; // 0
    f32 mFeedbackGain; // 4
    f32 mDamping; // 8
    bool mIsSurround; // C
    u8 unkD[0x3];
};

// An echo that the CPU works out, a frame of 160 samples at a time.
// 0x58 bytes, as far as is known
class nn::snd::SoftwareDelay
{
public:
    SoftwareDelay(); // 001F9CF0
    bool initialize(); // 001F9960
    void process(nn::snd::AuxBusData* samples); // 001F9A1C
    bool assignWorkBuffer(s32 buffer, s32 size); // 001F9B28
    void releaseWorkBuffer(); // 001F9B40
    s32 getWorkBufferSize(); // 001F9B4C
    void finalize(); // 001F9B68
    bool setParam(nn::snd::DelayParam* param); // 001F9BC4

    u8 unk0[0x4];
    nn::snd::DelayParam mParam; // 4
    s32 mWorkBuffer; // 14
    s32 mWorkBufferSize; // 18
    s32* mLines[4]; // 1C
    s32 mFilterStates[4]; // 2C
    s32 mDelayFrames; // 3C
    s32 mCurrentFrame; // 40
    s32 mFeedbackCoef; // 44
    s32 mInputCoef; // 48
    s32 mDampingCoef; // 4C
    s32 mMaxDelayTime; // 50
    bool mIsMaxSurround; // 54
    u8 mChannelNum; // 55
    bool mIsInitialized; // 56
    u8 unk57[0x1];
};

// 0x10 bytes, as far as is known
struct S_003927E0
{
    S_003927E0* unk0; // 0
    u8 unk4; // 4
    u8 unk5[0x3];
    S_0022B0C4* unk8; // 8
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_0022B0C4
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
class nw::snd::internal::LoadItemInfo
{
public:
    LoadItemInfo(); // 002BECAC

    s32 mItemId; // 0
    void* mAddress; // 4
};

// 0xc bytes, as far as is known
class nn::snd::ReverbFilterSize
{
public:
    s32 mCombLengths[2]; // 0
    s32 mAllPassLength; // 8
};

// The echo and reverb of a stage, chosen by the stage's name in SoundData/AudioEffectTable.
// 0x40 bytes, as far as is known
class al::AudioEffect : public sead::IDisposer
{
public:
    AudioEffect(); // 001DF430
    ~AudioEffect(); // 001DF47C
    virtual void init(const char* stageName); // 001DEEF4 v08
    virtual void finalize(); // 001DF3EC v0C
    virtual void update(); // 001E1E08 v10

    al::AudioEffectAreaChecker* mAreaChecker; // 10
    nn::snd::SoftwareDelay* mDelay; // 14
    nn::snd::SoftwareReverb* mReverb; // 18
    nn::snd::DelayParam* mDelayParam; // 1C
    nn::snd::ReverbParam* mReverbParam; // 20
    s32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
    s32 unk30; // 30
    s32 mDelayParamNum; // 34
    const char* mDelayName; // 38
    const char* mReverbName; // 3C
};

// For the reverb that the program calculates itself, not the DSP.
// 0x20 bytes, as far as is known
class nn::snd::ReverbParam
{
public:
    s32 mEarlyReflectionTime; // 0
    s32 mFusedTime; // 4
    s32 mPreDelayTime; // 8
    f32 mColoration; // C
    f32 mDamping; // 10
    nn::snd::ReverbFilterSize* mFilterSize; // 14
    f32 mEarlyGain; // 18
    f32 mFusedGain; // 1C
};

namespace nw { namespace snd { namespace SoundSystem { void clearEffect(s32 bus, s32 fadeTime); } } } // 0022AF20
namespace nw { namespace snd { namespace SoundSystem { bool appendEffect(s32 bus, nn::snd::SoftwareDelay* delay); } } } // 002BA558
namespace nw { namespace snd { namespace SoundSystem { bool appendEffect(s32 bus, nn::snd::SoftwareReverb* reverb); } } } // 002BA5A0

extern nn::snd::ReverbFilterSize sDefaultReverbFilterSize;
