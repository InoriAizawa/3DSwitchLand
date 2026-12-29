#include "Item/LifeTimer.hpp"
#include "Library/Layout/PaneTextBuffer.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Types.hpp"

void LifeTimer::update()
{
    al::IUseAudioKeeper* actor;
    const char* seName;
    if (!mIsEnd) {
        s32 time = mTime - 1;
        bool isSound = mIsSound;
        mTime = time;
        if (isSound) {
            if (time <= 0x5A) {
                seName = "TimerFast";
                actor = (al::IUseAudioKeeper*)(void*)mActor;
                if (!actor) goto L17;
            } else {
                seName = "TimerNormal";
                actor = (al::IUseAudioKeeper*)(void*)mActor;
                if (!actor) goto L17;
            }
            actor = (al::IUseAudioKeeper*)((u8*)actor + 0x8);
        L17:;
            al::holdSeWithParam(actor, seName, 2);
            time = mTime;
        }
        if (time > 0 && !mActor->mFlags.mIsClipped && !mActor->mFlags.mIsDead) {
            s32 time2 = mTime;
            if (time2 <= mBlinkStartTime && mIsBlink) {
                s32 blinkInterval = !mIsSteadyBlink ? (time2 < 0x2D ? 3 : 5) : 4;
                al::LiveActor* actor2 = mActor;
                if ((time2 / blinkInterval & 1) != 0) {
                    if (actor2->mFlags.mIsHideModel) al::showModel(mActor);
                    mIsVisible = true;
                    return;
                }
                if (!actor2->mFlags.mIsHideModel) al::hideModel(mActor);
                if (mIsVisible) {
                    al::IUseAudioKeeper* actor3 = (al::IUseAudioKeeper*)(void*)mActor;
                    if (actor3) actor3 = (al::IUseAudioKeeper*)((u8*)actor3 + 0x8);
                    al::startSeByAction(actor3, "Blink");
                    mIsVisible = false;
                }
            }
        } else {
            bool isBlink = mIsBlink;
            mIsEnd = true;
            mTime = 0;
            if (isBlink && !mActor->mFlags.mIsDead && !mActor->mFlags.mIsClipped && mActor->mFlags.mIsHideModel && mActor->mFlags.mIsHideModel) al::showModel(mActor);
            if (mIsSound) {
                al::IUseAudioKeeper* actor4 = (al::IUseAudioKeeper*)(void*)mActor;
                if (actor4) actor4 = (al::IUseAudioKeeper*)((u8*)actor4 + 0x8);
                al::startSe(actor4, "TimerEnd");
            }
        }
    }
}

LifeTimer::LifeTimer(al::LiveActor* actor, bool isBlink, bool isSound)
{
    mIsEnd = true;
    mIsSteadyBlink = false;
    mTime = 0;
    mBlinkStartTime = 0;
    mIsVisible = false;
    mActor = actor;
    mIsBlink = isBlink;
    mIsSound = isSound;
}
