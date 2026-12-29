#include "Library/Action/ActionSe.hpp"

#include "Library/Sound/AudioKeeperIsPlayingSe.hpp"
#include "Types.hpp"

void al::ActionSe::updateOneShot(al::AudioKeeper* audioKeeper, s32 unused1, s32 unused2, f32 frame, f32 frameRate)
{
    if (!mIsPlayed) {
        al::ActionSeInfo* info = mInfo;
        f32 endFrame = info->mEndFrame;
        if (endFrame >= 0.0f && frame - frameRate < endFrame && frame >= endFrame) {
            audioKeeper->stopSe(info->mSeId, 0);
            return;
        }
        f32 startFrame = info->mStartFrame;
        if (frame - frameRate < startFrame && frame >= startFrame) {
            if (info->mIsOnce) mIsPlayed = true;
            audioKeeper->startSe(info->mSeId, info->mProperty, info->mEmitterName, 0);
        }
    }
}

void al::ActionSe::updateHold(al::AudioKeeper* audioKeeper, f32 frame, f32 frameRate)
{
    al::ActionSeInfo* info = mInfo;
    f32 endFrame = info->mEndFrame;
    if (endFrame >= 0.0f && frame - frameRate < endFrame && frame >= endFrame) {
        mIsHolding = false;
        audioKeeper->stopSe(info->mSeId, 0);
        return;
    }
    if (!mIsHolding) {
        f32 startFrame = info->mStartFrame;
        if (!(frame - frameRate < startFrame)) return;
        if (!(frame >= startFrame)) return;
        mIsHolding = true;
    }
    audioKeeper->holdSe(info->mSeId, info->mProperty, info->mEmitterName, 2, 0);
}

void al::ActionSe::update(al::AudioKeeper* audioKeeper, f32 frame, f32 frameRate)
{
    ((void (*)(s32, s32))mUpdateFunc)((s32)this, (s32)audioKeeper);
}

al::ActionSe::ActionSe(al::ActionSeInfo* info)
{
    mUpdateFunc = NULL;
    mIsHolding = false;
    mIsPlayed = false;
    mInfo = info;
    mUpdateFunc = info->mIsHold ? (void*)&method<al::ActionSe, al::AudioKeeper*, f32, f32, &al::ActionSe::updateHold> : (void*)&method<al::ActionSe, al::AudioKeeper*, s32, s32, f32, f32, &al::ActionSe::updateOneShot>;
}
