#pragma once

#include "Library/Nn/SndOutputMode.hpp"
#include "Library/Nw/Channel.hpp"
#include "Library/Nw/LinkListImpl.hpp"
#include "Types.hpp"

namespace nn { namespace snd { class AuxBusData; } }
namespace nn { namespace snd { class SoftwareDelay; } }
namespace nn { namespace snd { class SoftwareReverb; } }
namespace nw { namespace snd { class FxBase; } }
namespace nw { namespace snd { namespace internal { namespace driver { class HardwareManager; } } } }

// Output mode, master volume and the effects on the two auxiliary buses.
// 0x2a0 bytes, as far as is known
class nw::snd::internal::driver::HardwareManager
{
public:
    HardwareManager(); // 002585BC
    void initialize(); // 002C33F0
    void finalize(); // 002C3BD8
    void update(); // 002C3968
    void finalizeEffects(s32 bus); // 002290C8
    f32 getOutputVolume(); // 00340638
    void setMasterVolume(s32 fadeFrames, f32 volume); // 002C38D8
    void setBiquadFilterCallback(s32 type, void* callback); // 002C3958
    void clearEffects(s32 bus, s32 fadeTime); // 002C34E0
    void setDelay(s32 bus, nn::snd::SoftwareDelay* delay); // 002C354C
    void setReverb(s32 bus, nn::snd::SoftwareReverb* reverb); // 002C35B0
    bool appendEffect(s32 bus, nw::snd::FxBase* effect); // 002C3614
    static void auxCallback(nn::snd::AuxBusData* data, s32 sampleNum, s32 bus); // 002C36B0
    nw::snd::internal::driver::HardwareManager* destruct(); // 002C3C30

    bool mIsInitialized; // 0
    SndOutputMode mOutputMode; // 1
    u8 mInterpolationType; // 2
    u8 unk3[0x1];
    nw::snd::internal::MoveValue mMasterVolume; // 4
    nw::snd::internal::MoveValue mResetVolume; // 14
    nw::snd::internal::MoveValue mAuxFadeVolumes[2]; // 24
    nw::snd::internal::MoveValue mAuxUserVolumes[2]; // 44
    nw::ut::internal::LinkListImpl mEffects[2]; // 64
    s32 mSavedAuxCallbacks[2]; // 7C
    s32 mBiquadFilterTable[128]; // 84
    s32 mSavedAuxCallbackArgs[2]; // 284
    u8 unk28C[0x4];
    s64 mEffectTicks[2]; // 290
};
