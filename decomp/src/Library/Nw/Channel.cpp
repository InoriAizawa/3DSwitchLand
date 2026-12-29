#include "Library/Nw/Channel.hpp"

#include "Library/Nn/SndDspInterfaceVoice.hpp"
#include "Library/Nn/SndVoiceManager.hpp"
#include "Library/Nw/ChannelStart.hpp"
#include "Library/Nw/EnvGeneratorUpdate.hpp"
#include "Library/Nw/HardwareManager.hpp"
#include "Library/Nw/InternalPoolImpl.hpp"
#include "Library/Nw/LinkListImpl.hpp"
#include "Library/Nw/LinkListNode.hpp"
#include "Library/Nw/SoundUtil.hpp"
#include "Library/Nw/StreamSoundPlayerCallback.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nn::snd::setAuxReturnVolume(s32 bus, f32 volume)
{
    sMasterSettings.setAuxReturnVolume(bus, volume);
}

void nw::snd::internal::MoveValue::setTarget(s32 frame, f32 target)
{
    s32 counter = mCounter;
    s32 frame2 = mFrame;
    f32 target2 = mTarget;
    if (counter < frame2) {
        f32 origin = mOrigin;
        target2 = (target2 - origin) * (f32)counter / (f32)frame2 + origin;
    }
    mOrigin = target2;
    mTarget = target;
    mFrame = frame;
    mCounter = 0;
}

void nw::snd::internal::driver::HardwareManager::finalizeEffects(s32 bus)
{
    s32 isEnd;
    nn::snd::clearAuxEffects((s8)bus);
    s32 busEffects = (s32)((u8*)this + bus * 12);
    if (field<s32>(busEffects, 0x64) == 0) return;
    nn::snd::clearAuxCallback((s8)bus);
    s32 busCallback = (s32)((u8*)this + bus * 8);
    field<s32>(busCallback, 0x290) = 0;
    field<s32>(busCallback, 0x294) = 0;
    s32 effectLink = field<s32>(busEffects, 0x68);
    s32 isListEnd = effectLink != busEffects + 0x68 ? 0 : 1;
    if ((isListEnd ^ 1) != 0) {
        do {
            vcall<void>((effectLink - 4), 0xC);
            effectLink = field<s32>(effectLink, 0x0);
            isEnd = effectLink != busEffects + 0x68 ? 0 : 1;
        } while ((isEnd ^ 1) != 0);
    }
    ((nw::ut::internal::LinkListImpl*)(busEffects + 0x64))->eraseRange((nw::ut::internal::LinkListNode*)field<s32>(busEffects, 0x68), (nw::ut::internal::LinkListNode*)(busEffects + 0x68));
}

void nn::snd::registerAuxCallback(s32 bus, s32 callback, s32 arg)
{
    sMasterSettings.registerAuxCallback(bus, callback, arg);
}

void* nw::snd::internal::PoolImpl::alloc()
{
    nw::snd::internal::PoolImpl* poolImpl;
    nw::snd::internal::PoolImpl* next = mNext;
    if (next) {
        mNext = next->mNext;
        poolImpl = next;
    } else {
        poolImpl = NULL;
    }
    return poolImpl;
}

void nw::snd::internal::PoolImpl::free(void* object)
{
    field<s32>(object, 0x0) = (s32)mNext;
    mNext = (nw::snd::internal::PoolImpl*)object;
}

void nw::snd::internal::driver::MultiVoice::appendWaveBuffer(s32 channel, nn::snd::WaveBuffer* buffer, bool isLast)
{
    mVoices[channel]->appendWaveBuffer(buffer, (s32)buffer, isLast);
    if (isLast) mLastWaveBuffer = buffer;
}

void nw::snd::internal::CurveLfoParam::initialize()
{
    mDepth = 0.0f;
    mRange = 1;
    mSpeed = 6.25f;
    mDelay = 0;
}

void nw::snd::internal::driver::MultiVoice::setFrontBypass(bool isFrontBypass)
{
    for (s32 i = 0; mVoiceNum > i; i++) {
        nn::snd::Voice* voices = mVoices[i];
        if (voices) voices->setFrontBypass(isFrontBypass);
    }
}

void nw::snd::internal::EnvGenerator::setHold(s32 hold)
{
    s32 squared = (hold + 1) * (hold + 1);
    mHold = (squared + ((u32)(squared >> 0x1F) >> 0x1E)) * 0x4000 >> 16;
}

void nw::snd::internal::EnvGenerator::setDecay(s32 decay)
{
    f32 decayRate;
    if (decay == 0x7F) {
        decayRate = 65535.0f;
    } else {
        decayRate = decay == 0x7E ? 24.0f : (decay >= 0x32 ? 60.0f / (f32)(0x7E - decay) : (f32)((decay << 1) + 1) * 0.0078125f) * 0.2f;
    }
    mDecay = decayRate;
}

void nw::snd::internal::EnvGenerator::setAttack(s32 attack)
{
    mAttack = sAttackTable[attack];
}

void nw::snd::internal::driver::Channel::stop()
{
    nw::snd::internal::driver::MultiVoice* voice = mVoice;
    if (voice) {
        voice->stop();
        mVoice->free();
        mVoice = NULL;
        mIsPaused = false;
        mIsActive = false;
        s32 callback = mCallback;
        if (callback != 0) ((void (*)(s32, s32, s32))callback)((s32)this, 0, mCallbackArg);
        if (mIsAllocated) {
            mIsAllocated = false;
            nw::snd::internal::driver::ChannelManager::getInstance()->free(this);
        }
    }
}
