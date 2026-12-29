#include "Library/Nn/SndVoiceMix.hpp"

#include "Library/Nn/SndDspInterfaceVoice.hpp"
#include "Library/Nn/SndVoiceImpl.hpp"
#include "Library/Nn/SndVoiceManager.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nn::snd::Voice::setMix(nn::snd::MixParam* mix)
{
    copy<4>(&mMix, mix);
    copy<4>((void*)mMix.mAuxBusA, (void*)mix->mAuxBusA);
    copy<4>((void*)mMix.mAuxBusB, (void*)mix->mAuxBusB);
    nn::snd::VoiceImpl* impl = mImpl;
    copy<4>(&impl->mMix, mix);
    copy<4>((void*)impl->mMix.mAuxBusA, (void*)mix->mAuxBusA);
    copy<4>((void*)impl->mMix.mAuxBusB, (void*)mix->mAuxBusB);
    impl->mDirtyFlags |= 1;
}

void nn::snd::VoiceImpl::sendMix()
{
    nn::snd::MixParam mixParam;
    s32 b3c[5];
    s32 b28[5];
    s32 b14[2];
    copy<5>(b3c, &mMix);
    copy<5>(b28, &mMix.mAuxBusA[1]);
    copy<2>(b14, &mMix.mAuxBusB[2]);
    f32 volume = mVolume;
    f32 x = field<f32>(b3c, 0x10) * volume;
    f32 x2 = field<f32>(b28, 0xC) * volume;
    f32 x3 = field<f32>(b3c, 0x4) * volume;
    f32 x4 = field<f32>(b3c, 0x8) * volume;
    f32 x5 = field<f32>(b28, 0x0) * volume;
    f32 x6 = field<f32>(b28, 0x10) * volume;
    f32 x7 = field<f32>(b28, 0x8);
    f32 x8 = field<f32>(b28, 0x4) * volume;
    f32 x9 = field<f32>(b14, 0x4);
    f32 x10 = field<f32>(b14, 0x0) * volume;
    f32 x11 = field<f32>(b3c, 0xC) * volume;
    mixParam.mMainBus[0] = field<f32>(b3c, 0x0) * volume;
    mixParam.mAuxBusA[0] = x;
    mixParam.mAuxBusB[0] = x2;
    mixParam.mMainBus[1] = x3;
    mixParam.mAuxBusA[1] = x5;
    mixParam.mAuxBusB[1] = x6;
    mixParam.mMainBus[2] = x4;
    mixParam.mAuxBusA[2] = x8;
    mixParam.mAuxBusB[2] = x10;
    mixParam.mMainBus[3] = x11;
    mixParam.mAuxBusA[3] = x7 * volume;
    mixParam.mAuxBusB[3] = x9 * volume;
    sDspInterface.setVoiceMix((u8)mId, &mixParam);
}
