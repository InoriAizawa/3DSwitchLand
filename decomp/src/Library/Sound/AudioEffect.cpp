#include "Library/Sound/AudioEffect.hpp"

#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nn/Dsp.hpp"
#include "Library/Nn/GxLowCommand.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Nn/SndSoftwareReverb.hpp"
#include "Library/Nw/WaveSound.hpp"
#include "Library/Resource/Resource.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Shadow/ShadowKeeperFind.hpp"
#include "Library/Sound/StageSe.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerParts.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern u8 data_003D7F5C[];

void al::AudioEffect::init(const char* stageName)
{
    s32 b60[1];
    s32 delayTime;
    const char* entryStageName;
    al::ByamlIter tableIter(al::findOrCreateResource("SoundData/AudioEffectTable")->getByml("AudioEffectTable"));
    s32 isUseDelay = 0;
    s32 isUseReverb = isUseDelay;
    al::ByamlIter delayListIter;
    al::ByamlIter delayIter;
    tableIter.tryGetIterByKey(&delayListIter, "StageEffectList");
    s32 stageNum = delayListIter.getSize();
    s32 i = 0;
    if (stageNum > 0) {
        for (;;) {
            delayListIter.tryGetIterByIndex(&delayIter, i);
            delayIter.tryGetStringByKey(&entryStageName, "StageName");
            if (al::isEqualString(stageName, entryStageName)) break;
            i++;
            if (i >= stageNum) goto L3F;
        }
        delayIter.tryGetStringByKey(&mDelayName, "DelayName");
        delayIter.tryGetStringByKey(&mReverbName, "ReverbName");
    }
L3F:;
    if (!mDelayName) {
        mDelayName = "Default";
        if (!"Default") goto L43;
    }
    isUseDelay = 1;
L43:;
    if (mReverbName) isUseReverb = 1;
    if (isUseDelay != 0) {
        mDelay = new nn::snd::SoftwareDelay();
        void* newDelayParam = operator new(16);
        if (newDelayParam) {
            field<s32>(newDelayParam, 0x0) = 0xFA;
            field<f32>(newDelayParam, 0x4) = 0.4f;
            field<f32>(newDelayParam, 0x8) = 0.5f;
            field<u8>(newDelayParam, 0xC) = 0;
        }
        mDelayParam = (nn::snd::DelayParam*)newDelayParam;
    }
    al::ByamlIter stageListIter;
    al::ByamlIter stageIter;
    tableIter.tryGetIterByKey(&stageListIter, "DelayParamList");
    s32 delayNum = stageListIter.getSize();
    s32 j = 0;
    mDelayParamNum = delayNum;
    if (delayNum > 0) {
        for (;;) {
            stageListIter.tryGetIterByIndex(&stageIter, j);
            stageIter.tryGetStringByKey((const char**)b60, "Name");
            if (al::isEqualString(mDelayName, (const char*)field<s32>(b60, 0x0))) break;
            j++;
            if (mDelayParamNum <= j) goto L9F;
        }
        delayTime = -1;
        stageIter.tryGetIntByKey(&delayTime, "DelayTime");
        mDelayParam->mDelayTime = delayTime;
        stageIter.tryGetFloatByKey(&mDelayParam->mFeedbackGain, "FeedbackGain");
        stageIter.tryGetFloatByKey(&mDelayParam->mDamping, "Damping");
        stageIter.tryGetBoolByKey(&mDelayParam->mIsSurround, "IsEnableSurround");
    }
L9F:;
    if (isUseDelay != 0) {
        mDelay->setParam(mDelayParam);
        s32 workBufferSize = mDelay->getWorkBufferSize();
        void* delayWork = operator new[](workBufferSize << 2);
        mDelay->assignWorkBuffer((s32)delayWork, workBufferSize);
    }
    if (isUseReverb != 0) {
        mReverb = new nn::snd::SoftwareReverb();
        void* newReverbParam = operator new(32);
        if (newReverbParam) {
            field<s32>(newReverbParam, 0x8) = 0x64;
            field<s32>(newReverbParam, 0x0) = 0x3C;
            field<s32>(newReverbParam, 0x4) = 0xFA0;
            field<f32>(newReverbParam, 0xC) = 0.5f;
            field<f32>(newReverbParam, 0x10) = 0.4f;
            field<f32>(newReverbParam, 0x18) = 0.6f;
            field<f32>(newReverbParam, 0x1C) = 0.4f;
            field<s32>(newReverbParam, 0x14) = (s32)&sDefaultReverbFilterSize;
        }
        mReverbParam = (nn::snd::ReverbParam*)newReverbParam;
        field<s32>(newReverbParam, 0x0) = 0x3C;
        mReverbParam->mEarlyGain = 0.6f;
        mReverbParam->mPreDelayTime = 0x50;
        mReverbParam->mFusedTime = 0x9C4;
        mReverbParam->mFusedGain = 0.9f;
        mReverbParam->mDamping = 0.82f;
        mReverbParam->mColoration = 0.6f;
        mReverb->setParam(mReverbParam);
        s32 workBufferSize3 = mReverb->getWorkBufferSize();
        void* reverbWork = operator new[](workBufferSize3 << 2);
        mReverb->assignWorkBuffer((s32)reverbWork, workBufferSize3);
    }
    mAreaChecker = new al::AudioEffectAreaChecker();
    nw::snd::internal::lockDriverCommand(b60);
    if (isUseDelay != 0) nw::snd::SoundSystem::appendEffect(0, mDelay);
    if (isUseReverb != 0) nw::snd::SoundSystem::appendEffect(1, mReverb);
    nw::snd::internal::unlockDriverCommand(b60);
}

void al::AudioEffect::finalize()
{
    nw::snd::SoundSystem::clearEffect(0, 0);
    nw::snd::SoundSystem::clearEffect(1, 0);
    nn::snd::SoftwareDelay* delay = mDelay;
    if (delay) delay->releaseWorkBuffer();
    nn::snd::SoftwareReverb* reverb = mReverb;
    if (!reverb) return;
    reverb->releaseWorkBuffer();
}

al::AudioEffect::AudioEffect()
{
    mAreaChecker = NULL;
    mDelay = NULL;
    mReverb = NULL;
    mDelayParam = NULL;
    mReverbParam = NULL;
    unk24 = 0;
    unk28 = 0;
    unk2C = 0;
    unk30 = 0;
    mDelayParamNum = 0;
    mDelayName = NULL;
    mReverbName = NULL;
}

al::AudioEffect::~AudioEffect()
{
    nw::snd::SoundSystem::clearEffect(0, 0);
    nw::snd::SoundSystem::clearEffect(1, 0);
    nn::snd::SoftwareDelay* delay = mDelay;
    if (delay) delay->releaseWorkBuffer();
    nn::snd::SoftwareReverb* reverb = mReverb;
    if (reverb) reverb->releaseWorkBuffer();
}

void al::AudioEffect::update()
{
    sead::Vector3f playerTrans;
    al::AudioEffectAreaChecker* areaChecker = mAreaChecker;
    sead::Vector3f* vector3f = &rp::tryGetPlayerTrans((al::LiveActor*)areaChecker);
    f32 x = vector3f->x;
    f32 y = vector3f->y;
    playerTrans.z = vector3f->z;
    playerTrans.x = x;
    playerTrans.y = y;
    areaChecker->mPreviousArea = areaChecker->mCurrentArea;
    areaChecker->mCurrentArea = al::findAreaObj("AudioEffectChangeArea", playerTrans);
}

al::AudioEffectAreaChecker::AudioEffectAreaChecker()
{
    mCurrentArea = NULL;
    mPreviousArea = NULL;
}

bool nn::snd::SoftwareDelay::assignWorkBuffer(s32 buffer, s32 size)
{
    s32 v;
    if (buffer != 0) {
        mWorkBuffer = buffer;
        mWorkBufferSize = size;
        v = 1;
    } else {
        v = 0;
    }
    return v;
}

void nn::snd::SoftwareDelay::releaseWorkBuffer()
{
    mWorkBuffer = 0;
}

s32 nn::snd::SoftwareDelay::getWorkBufferSize()
{
    s32 v = mDelayFrames * mChannelNum;
    return v * 0x280 + 32;
}

void nn::snd::SoftwareDelay::finalize()
{
    if (!mIsInitialized) return;
    mIsInitialized = false;
    mParam.mDelayTime = 0;
    mParam.mFeedbackGain = 0.0f;
    mParam.mDamping = 0.0f;
    field<s32>(this, 0x10) = 0;
    s32 channelNum = mChannelNum;
    if (channelNum != 0) {
        s32 i = 0;
        do {
            channelNum--;
            s32 v = (s32)((u8*)this + i * 4);
            i++;
            field<s32>(v, 0x1C) = 0;
        } while (channelNum != 0);
    }
}

bool nn::snd::SoftwareDelay::setParam(nn::snd::DelayParam* param)
{
    f32 damping = param->mDamping;
    if (!(damping < 0.0f) && damping <= 1.0f) {
        f32 feedbackGain = param->mFeedbackGain;
        if (!(feedbackGain < 0.0f) && feedbackGain <= 1.0f && (mIsInitialized != 1 || ((u32)param->mDelayTime <= (u32)mMaxDelayTime && (mIsMaxSurround || param->mIsSurround != 1)))) {
            s32 scaledSamples = (s32)(((s64)((u64)(u32)(s32)(s32)0xD6853CC1 * (u32)(param->mDelayTime * 0x3E8))) >> 32);
            mDelayFrames = (u32)scaledSamples >> 0xC;
            if ((s32)((u32)scaledSamples >> 0xC) == 0) mDelayFrames = 1;
            mChannelNum = param->mIsSurround ? 4 : 2;
            mFeedbackCoef = toInt(param->mFeedbackGain * 128.0f);
            f32 limitedDamping = param->mDamping;
            if (limitedDamping > 0.95f) limitedDamping = 0.95f;
            mInputCoef = toInt((1.0f - limitedDamping) * 128.0f);
            mDampingCoef = toInt(limitedDamping * 128.0f);
            mParam = *param;
            return true;
        }
    }
    return false;
}

nn::snd::SoftwareDelay::SoftwareDelay()
{
    field<s32>(this, 0x0) = (s32)data_003D7F5C;
    mParam.mDelayTime = 0xFA;
    mParam.mFeedbackGain = 0.4f;
    mParam.mDamping = 0.5f;
    mParam.mIsSurround = false;
    mWorkBuffer = 0;
    mWorkBufferSize = 0;
    mCurrentFrame = 0;
    mInputCoef = 0x10000;
    mFeedbackCoef = 0;
    s32 i = 4;
    mDampingCoef = 0;
    mChannelNum = i;
    s32 v = 0;
    mIsInitialized = false;
    do {
        s32 v2 = (s32)((u8*)this + v * 4);
        i--;
        v++;
        field<s32>(v2, 0x1C) = 0;
    } while (i != 0);
    u8 channelNum = mChannelNum;
    if (channelNum != 0) {
        s32** p = &mLines[3];
        if ((channelNum & 1) != 0) {
            p[1] = NULL;
            p = &p[1];
        }
        u8 channelNum2 = mChannelNum;
        s32 v3 = channelNum2 >> 1;
        if (v3 != 0) {
            do {
                p[1] = NULL;
                v3--;
                p[2] = NULL;
                p = &p[2];
            } while (v3 != 0);
        }
    }
}

bool nn::snd::SoftwareReverb::assignWorkBuffer(s32 buffer, s32 size)
{
    s32 v;
    if (buffer != 0) {
        mWorkBuffer = buffer;
        mWorkBufferSize = size;
        v = 1;
    } else {
        v = 0;
    }
    return v;
}

void nn::snd::SoftwareReverb::releaseWorkBuffer()
{
    mWorkBuffer = 0;
}

// How many frames of the sound processor (4.888 ms, 160 samples) a time takes. The game takes at least 4.888 ms,
// but the console rounds toward zero, and so that comes out as no frame at all.
static s32 framesOf(u32 milliSeconds)
{
    return milliSeconds > 4.888f ? (u32)(milliSeconds * 0.20458265f) : 0;
}

// Both channels' lines, and room to align them.
s32 nn::snd::SoftwareReverb::getWorkBufferSize()
{
    s32 length = framesOf(mParam.mEarlyReflectionTime) * 160 + framesOf(mParam.mPreDelayTime) * 160;
    length += mFilterSize.mCombLengths[0] + mFilterSize.mCombLengths[1] + mFilterSize.mAllPassLength;
    return length * sizeof(s32) * 2 + 32;
}

void nn::snd::SoftwareReverb::finalize()
{
    if (mIsInitialized) {
        mIsInitialized = false;
        mEarlyLines[0] = NULL;
        mPreDelayLines[0] = NULL;
        mCombLines[0][0] = NULL;
        mCombLines[0][1] = NULL;
        mAllPassLines[0] = NULL;
        mEarlyLines[1] = NULL;
        mPreDelayLines[1] = NULL;
        mCombLines[1][0] = NULL;
        mCombLines[1][1] = NULL;
        mAllPassLines[1] = NULL;
    }
}

bool nn::snd::SoftwareReverb::setParam(nn::snd::ReverbParam* param)
{
    f32 coloration = param->mColoration;
    if (!(coloration < 0.0f) && coloration <= 1.0f) {
        f32 damping = param->mDamping;
        if (!(damping < 0.0f) && damping <= 1.0f) {
            f32 earlyGain = param->mEarlyGain;
            if (!(earlyGain < 0.0f) && earlyGain <= 1.0f) {
                f32 fusedGain = param->mFusedGain;
                if (!(fusedGain < 0.0f) && fusedGain <= 1.0f) {
                    nn::snd::ReverbFilterSize* filterSize = param->mFilterSize;
                    if ((!filterSize || (filterSize->mCombLengths[0] != 0 && filterSize->mCombLengths[1] != 0 && filterSize->mAllPassLength != 0)) && (mIsInitialized != 1 || ((u32)param->mEarlyReflectionTime <= (u32)mMaxEarlyReflectionTime && (u32)param->mPreDelayTime <= (u32)mMaxPreDelayTime && (!filterSize || ((u32)filterSize->mCombLengths[0] <= (u32)mMaxFilterSize.mCombLengths[0] && (u32)filterSize->mCombLengths[1] <= (u32)mMaxFilterSize.mCombLengths[1] && (u32)filterSize->mAllPassLength <= (u32)mMaxFilterSize.mAllPassLength))))) {
                        copy<4>(&mParam, param);
                        copy<4>(&mParam.mDamping, &param->mDamping);
                        nn::snd::ReverbFilterSize* filterSize2 = mParam.mFilterSize;
                        if (filterSize2) {
                            mFilterSize = *filterSize2;
                            mParam.mFilterSize = &mFilterSize;
                        }
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

void nw::snd::SoundSystem::clearEffect(s32 bus, s32 fadeTime)
{
    nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
    void* command = instance->allocCommand(7);
    field<s32>(command, 0xC) = instance->mWriteIndex;
    field<u8>(command, 0x4) = 0x35;
    field<u8>(command, 0x10) = bus;
    field<s32>(command, 0x18) = fadeTime;
    instance->pushCommand(command);
    instance->waitCommandReply(instance->flushCommand(true));
}

void nw::snd::internal::DriverCommandManager::waitCommandReply(u32 tag)
{
    s32 reply;
    do {
        reply = mReplyQueue.dequeue_0039285C();
        mFinishedTag = field<s32>(reply, 0x8);
        s32 lastCommand = reply;
        if (lastCommand != 0) {
            for (;;) {
                s32 nextCommand = field<s32>(lastCommand, 0x0);
                if (nextCommand == 0) break;
                lastCommand = nextCommand;
            }
            s32 readIndex = field<s32>(lastCommand, 0xC);
            mReadIndex = readIndex;
            mIsMemoryFull = false;
            if ((s32)mWriteIndex == readIndex) {
                mReadIndex = 0;
                mWriteIndex = 0;
            }
        }
    } while (field<s32>(reply, 0x8) != (s32)tag);
}

void nw::snd::internal::WaveSound::onDataLoaded(bool isLoaded, nw::snd::internal::LoadItemInfo* waveSoundData, nw::snd::internal::WaveSound* sound)
{
    sound->mIsLoading = false;
    if (!isLoaded) {
        sound->stop(0);
        return;
    }
    void* address = waveSoundData->mAddress;
    nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
    void* command = instance->allocCommand(0xC);
    field<s32>(command, 0xC) = instance->mWriteIndex;
    field<u8>(command, 0x4) = 0x24;
    field<s32>(command, 0x10) = (s32)&sound->mPlayer;
    field<s32>(command, 0x14) = (s32)address;
    field<s32>(command, 0x18) = sound->mStartInfo.mIndex;
    field<s32>(command, 0x1C) = sound->mStartInfo.mStartOffsetType;
    field<s32>(command, 0x20) = sound->mStartInfo.mStartOffset;
    field<s32>(command, 0x24) = (s32)sound->mStartInfo.mCallback;
    field<s32>(command, 0x28) = sound->mStartInfo.mCallbackArg;
    field<u8>(command, 0x2C) = 0;
    instance->pushCommand(command);
    nw::snd::internal::DriverCommandManager* instanceForTaskThread = nw::snd::internal::DriverCommandManager::getInstanceForTaskThread();
    void* taskCommand = instanceForTaskThread->allocCommand(6);
    field<s32>(taskCommand, 0xC) = instanceForTaskThread->mWriteIndex;
    field<u8>(taskCommand, 0x4) = 0x38;
    field<s32>(taskCommand, 0x14) = (s32)&sound->mPlayerHeapDataManager;
    field<s32>(taskCommand, 0x10) = (s32)&sound->mPlayer;
    instanceForTaskThread->pushCommand(taskCommand);
    instanceForTaskThread->flushCommand(true);
}

u32 nw::snd::internal::DriverCommandManager::flushCommand(bool isForce)
{
    if (mCommandListBegin == 0) {
        if (!isForce) return 0;
        void* command = allocCommand(4);
        field<s32>(command, 0xC) = mWriteIndex;
        field<u8>(command, 0x4) = 0;
        s32 commandListEnd = mCommandListEnd;
        if (commandListEnd != 0) {
            field<s32>(commandListEnd, 0x0) = (s32)command;
        } else {
            mCommandListBegin = (s32)command;
        }
        mCommandListEnd = (s32)command;
        field<s32>(command, 0x0) = 0;
    }
    s32 commandListBegin = mCommandListBegin;
    s32 commandTag = mCommandTag;
    set_cp15<7, 10, 0, 5>(0);
    if (!isForce) {
        if (!((nn::os::BlockingQueue*)this)->tryEnqueue_003927E0(commandListBegin)) return 0;
    } else {
        ((nn::os::BlockingQueue*)this)->enqueue_00392930(commandListBegin);
    }
    field<s32>(mCommandListBegin, 0x8) = commandTag;
    mCommandTag++;
    mCommandListBegin = 0;
    mCommandListEnd = 0;
    return commandTag;
}

bool nw::snd::SoundSystem::appendEffect(s32 bus, nn::snd::SoftwareDelay* delay)
{
    nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
    void* command = instance->allocCommand(6);
    field<s32>(command, 0xC) = instance->mWriteIndex;
    field<u8>(command, 0x4) = 0x33;
    field<u8>(command, 0x10) = bus;
    field<s32>(command, 0x14) = (s32)delay;
    instance->pushCommand(command);
    return true;
}

bool nw::snd::SoundSystem::appendEffect(s32 bus, nn::snd::SoftwareReverb* reverb)
{
    nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
    void* command = instance->allocCommand(6);
    field<s32>(command, 0xC) = instance->mWriteIndex;
    field<u8>(command, 0x4) = 0x34;
    field<u8>(command, 0x10) = bus;
    field<s32>(command, 0x14) = (s32)reverb;
    instance->pushCommand(command);
    return true;
}

bool nn::os::BlockingQueue::tryEnqueue_003927E0(s32 data)
{
    s32 lock[1];
    new (lock) nn::os::BarrierScopedLock(&mLock);
    s32 usedNum = mUsedNum;
    s32 capacity = mCapacity;
    if ((u32)capacity <= (u32)usedNum) {
        (((nn::os::BarrierScopedLock*)(nn::os::BarrierScopedLock*)lock))->~BarrierScopedLock();
        return false;
    }
    mBuffer[(u32)(usedNum + mFirst) % (u32)capacity] = data;
    mUsedNum++;
    if (mWaitingDequeueNum > 0) mNotEmptySemaphore.release_00205E70(1);
    (((nn::os::BarrierScopedLock*)(nn::os::BarrierScopedLock*)lock))->~BarrierScopedLock();
    return true;
}

s32 nn::os::BlockingQueue::dequeue_0039285C()
{
    s32 lock[1];
    s32 v2;
    s32 v13;
    do {
        s32 v = ldrex((s32)&mWaitingDequeueNum);
        v2 = strex(v + 1, (s32)&mWaitingDequeueNum);
    } while (v2 != 0);
    set_cp15<7, 10, 0, 4>(0);
    for (;;) {
        new (lock) nn::os::BarrierScopedLock(&mLock);
        if (mUsedNum > 0) break;
        (((nn::os::BarrierScopedLock*)(nn::os::BarrierScopedLock*)lock))->~BarrierScopedLock();
        mNotEmptySemaphore.acquire_001EFC8C();
    }
    s32 data = mBuffer[mFirst];
    mFirst = (u32)(mFirst + 1) % (u32)mCapacity;
    mUsedNum--;
    if (mWaitingEnqueueNum > 0) mNotFullSemaphore.release_00205E70(1);
    (((nn::os::BarrierScopedLock*)(nn::os::BarrierScopedLock*)lock))->~BarrierScopedLock();
    do {
        s32 v12 = ldrex((s32)&mWaitingDequeueNum);
        v13 = strex(v12 - 1, (s32)&mWaitingDequeueNum);
    } while (v13 != 0);
    set_cp15<7, 10, 0, 4>(0);
    return data;
}

void nn::os::BlockingQueue::enqueue_00392930(s32 data)
{
    s32 lock[1];
    s32 usedNum;
    s32 v2;
    s32 v13;
    do {
        s32 v = ldrex((s32)&mWaitingEnqueueNum);
        v2 = strex(v + 1, (s32)&mWaitingEnqueueNum);
    } while (v2 != 0);
    set_cp15<7, 10, 0, 4>(0);
    for (;;) {
        new (lock) nn::os::BarrierScopedLock(&mLock);
        usedNum = mUsedNum;
        if ((u32)mCapacity > (u32)usedNum) break;
        (((nn::os::BarrierScopedLock*)(nn::os::BarrierScopedLock*)lock))->~BarrierScopedLock();
        mNotFullSemaphore.acquire_001EFC8C();
    }
    mBuffer[(u32)(mFirst + usedNum) % (u32)mCapacity] = data;
    mUsedNum++;
    if (mWaitingDequeueNum > 0) mNotEmptySemaphore.release_00205E70(1);
    (((nn::os::BarrierScopedLock*)(nn::os::BarrierScopedLock*)lock))->~BarrierScopedLock();
    do {
        s32 v12 = ldrex((s32)&mWaitingEnqueueNum);
        v13 = strex(v12 - 1, (s32)&mWaitingEnqueueNum);
    } while (v13 != 0);
    set_cp15<7, 10, 0, 4>(0);
}
