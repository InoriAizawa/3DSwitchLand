#include "Library/Nw/SoundInstanceManager.hpp"

#include "Library/Nw/BasicSound.hpp"
#include "Library/Nw/BasicSoundPlayer.hpp"
#include "Library/Nw/Channel.hpp"
#include "Library/Nw/LinkListNode.hpp"
#include "Library/Nw/RuntimeTypeInfo.hpp"
#include "Library/Nw/StreamSound.hpp"
#include "Library/Nw/StreamSoundHandle.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nw::snd::internal::StreamSound::detachTempSpecialHandle()
{
    mStreamSoundHandle->detachSound();
}

void nw::snd::internal::StreamSound::initialize()
{
    nw::snd::internal::driver::BasicSoundPlayer* player = getBasicSoundPlayer();
    nw::snd::internal::DriverCommandManager* driverCommandManager = nw::snd::internal::DriverCommandManager::getInstance();
    if (!player->mFinalizedEvent.tryWait()) {
        driverCommandManager->flushCommand(true);
        player->mFinalizedEvent.wait();
    }
    nw::snd::internal::BasicSound::initialize();
    s32 trackIndex = 0;
    mStreamSoundHandle = NULL;
    do {
        nw::snd::internal::MoveValue* moveValue = &mTrackVolumes[trackIndex];
        trackIndex++;
        moveValue->mOrigin = 0.0f;
        moveValue->mTarget = 0.0f;
        moveValue->mCounter = 0;
        moveValue->mTarget = 1.0f;
        moveValue->mFrame = 1;
    } while (trackIndex < 4);
    mIsInitialized = true;
}

void nw::snd::internal::StreamSound::updateParam()
{
    f32 volume;
    nw::snd::internal::BasicSound::updateParam();
    nw::snd::internal::DriverCommandManager* driverCommandManager = nw::snd::internal::DriverCommandManager::getInstance();
    s32 trackIndex = 0;
    s32 restFlags = mAllocateTrackFlags;
    do {
        if ((restFlags & 1) != 0) {
            void* command = driverCommandManager->allocCommand(7);
            field<s32>(command, 0xC) = driverCommandManager->mWriteIndex;
            field<u8>(command, 0x4) = 0x2C;
            field<s32>(command, 0x14) = lsl(1, trackIndex);
            nw::snd::internal::MoveValue* moveValue = &mTrackVolumes[trackIndex];
            field<s32>(command, 0x10) = (s32)&mPlayer;
            s32 counter = moveValue->mCounter;
            s32 frame = moveValue->mFrame;
            s32 isFinished = counter < frame ? 0 : 1;
            if (isFinished != 0) {
                volume = moveValue->mTarget;
            } else {
                f32 origin = moveValue->mOrigin;
                volume = (moveValue->mTarget - origin) * (f32)counter / (f32)frame + origin;
            }
            field<f32>(command, 0x18) = volume;
            driverCommandManager->pushCommand(command);
        }
        trackIndex++;
        restFlags = (u32)restFlags >> 1;
    } while ((u32)trackIndex < 4);
}

void nw::snd::internal::StreamSound::setTrackVolume(u32 trackFlags, s32 fadeFrames, f32 volume)
{
    f32 currentVolume;
    s32 trackIndex = 0;
    s32 zeroCounter = trackIndex;
    s32 restFlags = mAllocateTrackFlags & trackFlags;
    if (volume < 0.0f) volume = 0.0f;
    while ((s32)trackFlags != 0) {
        if ((restFlags & 1) != 0) {
            nw::snd::internal::MoveValue* moveValue = &mTrackVolumes[trackIndex];
            s32 counter = moveValue->mCounter;
            s32 frame = moveValue->mFrame;
            s32 isFinished = counter < frame ? 0 : 1;
            if (isFinished != 0) {
                currentVolume = moveValue->mTarget;
            } else {
                f32 origin = moveValue->mOrigin;
                currentVolume = (moveValue->mTarget - origin) * (f32)counter / (f32)frame + origin;
            }
            moveValue->mOrigin = currentVolume;
            moveValue->mTarget = volume;
            moveValue->mFrame = fadeFrames;
            moveValue->mCounter = zeroCounter;
        }
        trackIndex++;
        restFlags = (u32)restFlags >> 1;
        if ((u32)trackIndex >= 4) break;
    }
}

void nw::snd::internal::StreamSound::updateMoveValue()
{
    s32 flagsFromTrack1;
    s32 counter2;
    s32 flagsFromTrack2;
    s32 counter3;
    nw::snd::internal::BasicSound::updateMoveValue();
    u16 allocateTrackFlags = mAllocateTrackFlags;
    if ((allocateTrackFlags & 1) == 0) {
        flagsFromTrack1 = allocateTrackFlags >> 1;
        if ((flagsFromTrack1 & 1) == 0) {
            flagsFromTrack2 = (u32)flagsFromTrack1 >> 1;
            if ((flagsFromTrack2 & 1) == 0) goto L22;
            goto L1B;
        }
    } else {
        s32 counter = mTrackVolumes[0].mCounter;
        if (counter < mTrackVolumes[0].mFrame) {
            mTrackVolumes[0].mCounter = counter + 1;
            flagsFromTrack1 = allocateTrackFlags >> 1;
            if ((flagsFromTrack1 & 1) == 0) {
                flagsFromTrack2 = (u32)flagsFromTrack1 >> 1;
                if ((flagsFromTrack2 & 1) == 0) goto L22;
                goto L1B;
            }
        } else {
            flagsFromTrack1 = allocateTrackFlags >> 1;
            if ((flagsFromTrack1 & 1) == 0) {
                flagsFromTrack2 = (u32)flagsFromTrack1 >> 1;
                if ((flagsFromTrack2 & 1) == 0) goto L22;
                goto L1B;
            }
        }
    }
    counter2 = mTrackVolumes[1].mCounter;
    if (counter2 < mTrackVolumes[1].mFrame) {
        mTrackVolumes[1].mCounter = counter2 + 1;
        flagsFromTrack2 = (u32)flagsFromTrack1 >> 1;
        if ((flagsFromTrack2 & 1) == 0) goto L22;
    } else {
        flagsFromTrack2 = (u32)flagsFromTrack1 >> 1;
        if ((flagsFromTrack2 & 1) == 0) goto L22;
    }
L1B:;
    counter3 = mTrackVolumes[2].mCounter;
    if (counter3 < mTrackVolumes[2].mFrame) mTrackVolumes[2].mCounter = counter3 + 1;
L22:;
    if ((s32)((u32)(flagsFromTrack2 << 0x1E) >> 0x1F) != 0) {
        s32 counter4 = mTrackVolumes[3].mCounter;
        if (counter4 < mTrackVolumes[3].mFrame) mTrackVolumes[3].mCounter = counter4 + 1;
    }
}

void nw::snd::internal::StreamSound::onUpdatePlayerPriority()
{
    nw::snd::internal::SoundInstanceManager* instanceManager = mInstanceManager;
    s32 priority = usat<7>(mPriority + mAmbientPriority);
    instanceManager->mPriorityList.erase(&mInstanceLink);
    nw::ut::internal::LinkListNode* next = instanceManager->mPriorityList.mNode.mNext;
    s32 isEnd = next != &instanceManager->mPriorityList.mNode ? 0 : 1;
    if ((isEnd ^ 1) != 0) {
        while (usat<7>(field<s32>(next, -0x84) + field<u8>(next, -0x3C)) <= priority) {
            next = next->mNext;
            s32 isEnd2 = next != &instanceManager->mPriorityList.mNode ? 0 : 1;
            if ((isEnd2 ^ 1) == 0) break;
        }
    }
    instanceManager->mPriorityList.insert(next, &mInstanceLink);
}

nw::snd::internal::driver::BasicSoundPlayer* nw::snd::internal::StreamSound::getBasicSoundPlayer()
{
    return &mPlayer;
}

bool nw::snd::internal::StreamSound::isAttachedTempSpecialHandle()
{
    s32 isAttached = (s32)mStreamSoundHandle;
    if (isAttached != 0) isAttached = 1;
    return isAttached;
}

void nw::snd::internal::StreamSound::finalize()
{
    if (!mIsInitialized) return;
    mIsInitialized = false;
    nw::snd::internal::BasicSound::finalize();
    nw::snd::internal::SoundInstanceManager* instanceManager = mInstanceManager;
    instanceManager->mPriorityList.erase(&mInstanceLink);
    finalize();
    instanceManager->mFreeList.insert(&instanceManager->mFreeList.mNode, &mInstanceLink);
}

nw::snd::internal::StreamSound::StreamSound(nw::snd::internal::SoundInstanceManager* instanceManager)
{
    mInstanceManager = instanceManager;
    mIsInitialized = false;
}

bool nw::snd::internal::StreamSound::isPrepared()
{
    return mIsPlayerAvailable ? mPlayer.mIsPrepared : 0;
}

nw::ut::internal::RuntimeTypeInfo* nw::snd::internal::StreamSound::getRuntimeTypeInfo()
{
    return &sStreamSoundTypeInfo;
}
