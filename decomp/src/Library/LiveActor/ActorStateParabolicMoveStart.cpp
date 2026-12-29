#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorOnGroundStep.hpp"
#include "Library/LiveActor/ActorStateParabolicMove.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/ParabolicPath.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/al__ActorStateParabolicMoveNrvMove.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern s32 sParabolicMoveTimeMin;
extern s32 sParabolicMoveTimeMax;

void al::ActorStateParabolicMove::start(const sead::Vector3f& targetPos, f32 height, f32 speed)
{
    sead::Vector3f up;
    sead::Vector3f* startPos = &al::getTrans(mActor);
    sead::Vector3f* gravity = &al::getGravity(mActor);
    f32 x5 = -gravity->y;
    f32 x6 = -gravity->z;
    up.x = -gravity->x;
    up.y = x5;
    up.z = x6;
    mPath->initFromUpVector(*startPos, targetPos, up, height);
    f32 pathLength = mPath->calcLength(32, 0.0f, 1.0f);
    s32 sParabolicMoveTimeMin2 = sParabolicMoveTimeMin;
    s32 sParabolicMoveTimeMax2 = sParabolicMoveTimeMax;
    s32 moveTime = toInt(pathLength / speed);
    if (moveTime < sParabolicMoveTimeMin2) {
        moveTime = sParabolicMoveTimeMin2;
    } else if (sParabolicMoveTimeMax2 < moveTime) {
        moveTime = sParabolicMoveTimeMax2;
    }
    mMoveTime = moveTime;
    al::setNerve((al::LiveActor*)this, &sActorStateParabolicMoveNrvMove);
}
