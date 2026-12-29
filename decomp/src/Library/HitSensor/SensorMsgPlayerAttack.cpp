#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"

#include "Enemy/HitSensor.hpp"
#include "Layout/SpotlightParts.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool al::isMsgPlayerFireBallAttack(u32 msg)
{
    return (s32)msg == 0x11 ? 1 : 0;
}

bool al::isMsgPlayerTailAttack(u32 msg)
{
    return (s32)msg == 0x12 ? 1 : 0;
}

bool al::isMsgPlayerBoomerangReflect(u32 msg)
{
    return (s32)msg == 0x16 ? 1 : 0;
}

bool al::isVelocitySlow(al::LiveActor* actor, f32 speed)
{
    al::ActorPoseKeeperBase* poseKeeper = actor->mPoseKeeper;
    s32 velocity = vcall<s32>(poseKeeper, 0x8);
    f32 x5 = field<f32>(velocity, 0x0);
    f32 x6 = field<f32>(velocity, 0x8);
    f32 x7 = field<f32>(velocity, 0x4);
    return x5 * x5 + x7 * x7 + x6 * x6 < speed * speed ? 1 : 0;
}

bool al::isMsgPlayerStatueTouch(u32 msg)
{
    return (s32)msg == 0xC ? 1 : 0;
}

bool al::isMsg8(u32 msg)
{
    return (s32)msg == 8 ? 1 : 0;
}

bool al::isSensorName(al::HitSensor* sensor, const char* name)
{
    return al::isEqualString(sensor->mName, name);
}

bool al::isMsgPlayerInvincibleAttack(u32 msg)
{
    return (s32)msg == 16 ? 1 : 0;
}

bool al::isMsgPlayerInvincibleTouch(u32 msg)
{
    return (s32)msg == 0x1E ? 1 : 0;
}

void al::calcLayoutPosFromWorldPos(sead::Vector3f* out, const sead::Vector3f& worldPos, f32 z)
{
    sead::Vector2f layoutPos;
    al::calcLayoutPosFromWorldPos(&layoutPos, worldPos);
    f32 x5 = layoutPos.x;
    f32 y = layoutPos.y;
    out->z = z;
    out->x = x5;
    out->y = y;
}

bool rp::tryAppear(al::LayoutActor* layout)
{
    if (layout->mIsAlive) return false;
    layout->appear();
    return true;
}
