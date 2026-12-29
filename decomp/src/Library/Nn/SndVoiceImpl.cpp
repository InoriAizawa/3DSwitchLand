#include "Library/Nn/SndVoiceImpl.hpp"

#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "Library/Nn/SndVoiceManager.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nn::snd::Voice::setVolume(f32 volume)
{
    mVolume = volume;
    nn::snd::VoiceImpl* impl = mImpl;
    impl->mVolume = volume;
    impl->mDirtyFlags |= 1;
}

nn::snd::VoiceImpl::VoiceImpl(s32 id)
{
    s32 v2;
    mId = id;
    mMix.mAuxBusB[0] = 0.0f;
    mMix.mAuxBusA[0] = 0.0f;
    mMix.mMainBus[0] = 0.0f;
    mMix.mAuxBusB[1] = 0.0f;
    mMix.mAuxBusA[1] = 0.0f;
    mMix.mMainBus[1] = 0.0f;
    mMix.mAuxBusB[2] = 0.0f;
    mMix.mAuxBusA[2] = 0.0f;
    mMix.mMainBus[2] = 0.0f;
    mMix.mAuxBusB[3] = 0.0f;
    mMix.mAuxBusA[3] = 0.0f;
    mMix.mMainBus[3] = 0.0f;
    mLock.mLock = 0;
    mLock.mLockCount = -1;
    mLock.mOwner = 0;
    do {
        s32 v = ldrex((s32)&mLock);
        v2 = strex(1, (s32)&mLock);
    } while (v2 != 0);
    mLock.mOwner = 0;
    mLock.mLockCount = 0;
    mSyncCount = 1;
    mDirtyFlags |= 0x8000;
}

void func_001FB410()
{

}

void nn::srv::unregisterNotificationHandler(u32 notificationId)
{
    nn::srv::NotificationHandlerLink* sSrvNotificationHandlers2 = sSrvNotificationHandlers;
    s32 handler = (s32)(sSrvNotificationHandlers2 ? (u8*)sSrvNotificationHandlers2 + -0x4 : (u8*)sSrvNotificationHandlers2);
    if (handler != 0) {
        while (field<s32>(handler, 0xC) != (s32)notificationId) {
            s32 link = handler != 0 ? handler + 4 : handler;
            s32 prev = (s32)sSrvNotificationHandlers2;
            if (sSrvNotificationHandlers2) {
                prev = (s32)sSrvNotificationHandlers2->mPrev;
                if (prev != 0) prev -= 4;
            }
            if (prev == handler) {
                handler = 0;
            } else {
                handler = field<s32>(link, 0x4);
                if (handler != 0) handler -= 4;
            }
            if (handler == 0) break;
        }
    }
    if (handler != 0) {
        s32 prevLink = field<s32>(handler, 0x4);
        s32 handlerLink = handler + 4;
        if (prevLink == handlerLink) {
            sSrvNotificationHandlers = NULL;
        } else {
            if ((u32)(s32)sSrvNotificationHandlers2 == (u32)handlerLink) sSrvNotificationHandlers = sSrvNotificationHandlers2->mNext;
            field<s32>(field<s32>(handlerLink, 0x4), 0x0) = prevLink;
            field<s32>(field<s32>(handlerLink, 0x0), 0x4) = field<s32>(handlerLink, 0x4);
        }
        field<s32>(handlerLink, 0x4) = 0;
        field<s32>(handlerLink, 0x0) = 0;
        field<s32>(handler, 0xC) = 0;
    }
}

void nn::srv::NotificationHandlerList::clear()
{
    nn::srv::NotificationHandlerLink* first = mFirst;
    if (first) {
        do {
            nn::srv::NotificationHandlerLink* notificationHandlerLink = first;
            first = first->mNext;
            notificationHandlerLink->mNext = NULL;
            notificationHandlerLink->mPrev = NULL;
        } while (first);
        mFirst = NULL;
    }
}

void nn::snd::VoiceImpl::setFilterFlags(u8 filterFlags)
{
    mFilterFlags = filterFlags;
    mDirtyFlags |= 4;
}
