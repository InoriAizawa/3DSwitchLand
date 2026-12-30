#include "Library/LiveActor/ActorAnimEnd.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Enemy/HitSensor.hpp"
#include "Library/Collision/SphereInterpolator.hpp"
#include "Library/LiveActor/HitSensorType.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Model/AnimPlayerSimple.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Resource/GraphicsFileSetup.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "Types.hpp"

bool al::isMtpAnimEnd(al::LiveActor* actor)
{
    return actor->mModelKeeper->mModelCtr->mMtpAnim->isAnimEnd();
}

bool al::isMtsAnimEnd(al::LiveActor* actor)
{
    return actor->mModelKeeper->mModelCtr->mMtsAnim->isAnimEnd();
}

s32 al::isSensorRide(al::HitSensor* a1)
{
    return a1->mType == cHitSensorType_Ride ? 1 : 0;
}

bool al::isVisAnimEnd(al::LiveActor* actor)
{
    return actor->mModelKeeper->mModelCtr->mVisAnim->isAnimEnd();
}

f32 al::normalizeAbs(f32 value, f32 min, f32 max)
{
    if (!(value >= 0.0f)) return -al::normalize(-value, min, max);
    return al::normalize(value, min, max);
}
