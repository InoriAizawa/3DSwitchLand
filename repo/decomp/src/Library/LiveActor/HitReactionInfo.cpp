#include "Library/LiveActor/HitReactionInfo.hpp"

#include "Library/LiveActor/AlHitReactionInfo.hpp"
#include "Types.hpp"

al::HitReactionInfo::HitReactionInfo()
{
    mReactionName = NULL;
    mEffectName = NULL;
    mEffectPosOffsetBetweenSensors = 0.0f;
    mSoundName = NULL;
    mCameraShakeName = NULL;
    mStopSceneFrame = -1;
    mIsStopSceneForHitEffect = true;
}
