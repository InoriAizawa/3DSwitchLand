#include "Library/LiveActor/ActorSensorTypeCheck.hpp"

#include "Enemy/HitSensor.hpp"
#include "Library/Collision/SphereInterpolator.hpp"
#include "Library/LiveActor/HitSensorType.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Resource/GraphicsFileSetup.hpp"
#include "Types.hpp"

s32 al::isSensorSimple(al::HitSensor* a1)
{
    HitSensorType type = a1->mType;
    return type != cHitSensorType_EnemySimple && type != cHitSensorType_MapObjSimple && type != cHitSensorType_Bindable ? 0 : 1;
}

bool al::isExistVisAnim(al::LiveActor* actor)
{
    s32 visAnim = (s32)actor->mModelKeeper->mModelCtr->mVisAnim;
    if (visAnim != 0) visAnim = 1;
    return visAnim;
}
