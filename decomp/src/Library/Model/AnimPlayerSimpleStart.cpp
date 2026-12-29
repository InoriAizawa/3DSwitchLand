#include "Library/Model/AnimPlayerSimpleStart.hpp"

#include "Library/Model/AnimPlayerSimple.hpp"
#include "Library/Nw/AnimEvaluator.hpp"
#include "Library/Sound/AudioKeeperIsPlayingSe.hpp"
#include "Library/Sound/SeList.hpp"
#include "Types.hpp"

void al::AnimPlayerSimple::setFrame(f32 frame)
{
    nw::gfx::AnimEvaluator* animObj = mAnimObj;
    f32 x = ((f32 (*)(s32, f32, f32, f32))animObj->mAnimFrameController.mPlayPolicy)((s32)animObj->mAnimFrameController.mUserData, animObj->mAnimFrameController.mStartFrame, animObj->mAnimFrameController.mEndFrame, frame);
    animObj->mAnimFrameController.mLastFrame = animObj->mAnimFrameController.mFrame;
    animObj->mAnimFrameController.mFrame = x;
    animObj->mIsCacheDirty = true;
    bindAnim(mAnimObj);
    mIsUpdated = true;
    mIsPlaying = true;
}

void al::AudioKeeper::invalidate()
{
    mSeList->stopAll(0);
    mIsValid = false;
}
