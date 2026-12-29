#pragma once

#include "Library/Sound/AudioEffect.hpp"
#include "Types.hpp"

namespace nn { namespace snd { class AuxBusData; } }
namespace nn { namespace snd { class SoftwareReverb; } }

// An echoing room that the CPU works out: early reflections, two comb filters side by side, an all-pass filter and a damping filter.
// 0x104 bytes
class nn::snd::SoftwareReverb
{
public:
    virtual void vf00() {}
    SoftwareReverb(); // 001FA590
    void process(nn::snd::AuxBusData* samples); // 001F9F40
    void updateCoefs(); // 001FA17C
    bool assignWorkBuffer(s32 buffer, s32 size); // 001FA348
    void releaseWorkBuffer(); // 001FA360
    s32 getWorkBufferSize(); // 001FA36C
    void finalize(); // 001FA40C
    bool setParam(nn::snd::ReverbParam* param); // 001FA44C
    void initialize(); // 001F9E18

    nn::snd::ReverbParam mParam; // 4
    s32 mWorkBuffer; // 24
    s32 mWorkBufferSize; // 28
    nn::snd::ReverbFilterSize mFilterSize; // 2C
    s32* mEarlyLines[4]; // 38
    s32* mPreDelayLines[4]; // 48
    s32* mCombLines[4][2]; // 58
    s32* mAllPassLines[4]; // 78
    s32 unk88; // 88
    s32 unk8C; // 8C
    s32 unk90; // 90
    s32 unk94; // 94
    s32 mEarlyLength; // 98
    s32 mEarlyPosition; // 9C
    s32 mPreDelayLength; // A0
    s32 mPreDelayPosition; // A4
    s32 mCombLengths[2]; // A8
    s32 mCombPositions[2]; // B0
    s32 mCombGains[2]; // B8
    s32 mAllPassLength; // C0
    s32 mAllPassPosition; // C4
    s32 mAllPassGain; // C8
    s32 mFilterStates[4]; // CC
    s32 mEarlyGain; // DC
    s32 mFusedGain; // E0
    s32 mInputCoef; // E4
    s32 mDampingCoef; // E8
    s32 mMaxEarlyReflectionTime; // EC
    s32 mMaxPreDelayTime; // F0
    nn::snd::ReverbFilterSize mMaxFilterSize; // F4
    bool mIsInitialized; // 100
    u8 unk101[0x3];
};
