#include "Enemy/NokonokoExeWalk.hpp"

#include "Enemy/Nokonoko.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/NokonokoNrvFallStart.hpp"
#include "Library/Nerve/NokonokoNrvTurn.hpp"
#include "Library/Rail/RailPointArg.hpp"
#include "MapObj/PropellerBlock.hpp"
#include "Math/Vector.hpp"

void Nokonoko::exeWalk()
{
    sead::Vector3f gravityAccel;
    sead::Vector3f gravityWork;
    sead::Vector3f walkVelocity;
    sead::Vector3f walkWork;
    if (al::isFirstStep(this) && !al::isSklAnimPlaying(this, "Walk", 0)) al::tryStartAction(this, "Walk");
    if (!al::isExistRail(this)) {
        sead::Vector3f* velocity = al::getVelocityPtr(this);
        walkWork.setMul(mFrontDir, 7.0f);
        walkVelocity = walkWork;
        *velocity = walkVelocity;
        sead::Vector3f* velocity2 = al::getVelocityPtr(this);
        gravityWork.setMul(al::getGravity(this), 15.0f);
        gravityAccel = gravityWork;
        velocity2->setAdd(*velocity2, gravityAccel);
        if (!al::isOnGround(this, 0)) {
            al::setNerve(this, &sNokonokoNrvFallStart);
            return;
        }
        if (al::isCollidedWallVelocity(this)) al::setNerve(this, &sNokonokoNrvTurn);
    } else {
        al::moveSyncRail(this, 7.0f);
        al::turnToRailDir(this, 5.0f);
        if (al::isRailReachedEdge(this)) al::setNerve(this, &sNokonokoNrvTurn);
    }
}
