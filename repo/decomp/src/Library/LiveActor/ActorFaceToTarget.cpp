#include "Library/LiveActor/ActorFaceToTarget.hpp"

#include "Item/CoinChargerStart.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Joint/JointLookAtAppend.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/ParallelDirection.hpp"
#include "Library/Movement/TurnMoveToPlayer.hpp"
#include "Library/Movement/WalkAndTurnToDirection.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerHeadPos.hpp"
#include "Save/GameDataFileReset.hpp"
#include "Types.hpp"

void rp::walkAndTurnToPlayer(al::LiveActor* actor, bool isAlongGround, f32 moveAccel, f32 gravity, f32 moveFriction, f32 turnSpeedDegree)
{
    sead::Vector3f toPlayerTmp;
    sead::Vector3f toPlayer;
    sead::Vector3f* playerTrans = &rp::tryGetPlayerTrans(actor);
    toPlayerTmp.setSub(*playerTrans, al::getTrans(actor));
    toPlayer = toPlayerTmp;
    al::walkAndTurnToDirection(actor, al::getFrontPtr(actor), toPlayer, isAlongGround, moveAccel, gravity, moveFriction, turnSpeedDegree);
}

void al::JointLookAtController::setTargetPos(const sead::Vector3f& targetPos)
{
    mIsValid = true;
    f32 targetX = targetPos.x;
    f32 targetY = targetPos.y;
    mTargetPos.z = targetPos.z;
    mTargetPos.x = targetX;
    mTargetPos.y = targetY;
}

void rp::getPlayerLookAtPos(sead::Vector3f* outPos)
{
    rp::getPlayerHeadPos(outPos);
}

void al::faceToTarget(al::LiveActor* actor, const sead::Vector3f& target)
{
    sead::Vector3f up;
    sead::Vector3f toTarget;
    sead::Vector3f toTargetTmp;
    sead::Quatf quat;
    toTargetTmp.setSub(target, al::getTrans(actor));
    toTarget = toTargetTmp;
    if (!al::normalizeOrZero(&toTarget) && !al::isParallelDirection(toTarget, al::getGravity(actor), 0.01f)) {
        sead::Vector3f* gravity = &al::getGravity(actor);
        f32 upY = -gravity->y;
        f32 upZ = -gravity->z;
        up.x = -gravity->x;
        up.y = upY;
        up.z = upZ;
        al::makeQuatUpFront(&quat, up, toTarget);
        al::updatePoseQuat(actor, quat);
    }
}
