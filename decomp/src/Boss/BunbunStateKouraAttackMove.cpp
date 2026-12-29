#include "Boss/BunbunStateKouraAttackMove.hpp"

#include "Boss/Bunbun.hpp"
#include "Boss/BunbunKouraAttackParam.hpp"
#include "Boss/BunbunParam.hpp"
#include "Boss/BunbunStateKouraAttack.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/Bug.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Camera/CameraCreate.hpp"
#include "Library/Camera/PropellerCameraLookAt.hpp"
#include "Library/Collision/CollidedWall.hpp"
#include "Library/Collision/VelocityRebound.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/MomentRollBall.hpp"
#include "Library/Math/RotateVec.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Movement/TurnFrontToDirH.hpp"
#include "Library/Movement/WalkAndTurnToDirection.hpp"
#include "Library/Nerve/BunbunStateKouraAttackNrvSpinSign.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Math/Vector.hpp"
#include "Save/GameDataFileReset.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"

void BunbunStateKouraAttack::exeChangeShell()
{
    if (al::isFirstStep((al::IUseNerve*)this)) al::tryStartAction(mBunbun, "ChangeShell");
    Bunbun* bunbun = mBunbun;
    sead::Vector3f* front = &al::getFront(bunbun);
    al::ActorParamMove* stopMove = mParam->mStopMove;
    al::walkAndTurnToDirection(bunbun, *front, false, stopMove->mMoveAccel, stopMove->mGravity, stopMove->mMoveFriction, stopMove->mTurnSpeedDegree);
    if (!al::isActionEnd(mBunbun)) return;
    al::LiveActor* shell = mShell;
    shell->appear();
    mColliderRadius = al::getColliderRadius(mBunbun);
    mColliderOffsetY = al::getColliderOffsetY(mBunbun);
    f32 shellRadius = al::getSensorRadius(mShell, "Body");
    al::setColliderRadius(mBunbun, shellRadius);
    f32 shellOffsetY = al::getSensorRadius(mShell, "Body");
    al::setColliderOffsetY(mBunbun, shellOffsetY);
    al::setColliderFollowFloor(mBunbun, false);
    al::setNerve((al::LiveActor*)this, &sBunbunStateKouraAttackNrvSpinSign);
}

bool BunbunStateKouraAttack::tryReboundWall()
{
    sead::Vector3f normal;
    sead::Vector3f backDir;
    bool isRebound = al::isCollidedWallVelocity(mBunbun);
    if (isRebound) {
        al::startHitReaction(mShell, "\222\265\202\313\225\324\202\350" /* 跳ね返り */);
        sead::Vector3f* wallNormal = al::getCollidedWallNormal(mBunbun);
        f32 normalX = wallNormal->x;
        f32 normalY = wallNormal->y;
        normal.z = wallNormal->z;
        normal.x = normalX;
        normal.y = normalY;
        bool isStraightHit = al::isReverseDirection(normal, al::getFront(mBunbun), 0.2f);
        Bunbun* bunbun = mBunbun;
        if (!isStraightHit) {
            if (!al::isReverseDirection(normal, al::getFront(bunbun), 0.8f)) {
                sead::Vector3f* front = &al::getFront(mBunbun);
                f32 backY = -front->y;
                f32 backZ = -front->z;
                backDir.x = -front->x;
                backDir.y = backY;
                backDir.z = backZ;
                al::turnFrontToDirDegreeH(mBunbun, &normal, backDir, 20.0f);
            }
        } else {
            sead::Vector3f* front2 = &al::getFront(bunbun);
            al::turnFrontToDirDegreeH(mBunbun, &normal, *front2, 30.0f);
        }
        al::reboundVecRestrict(al::getVelocityPtr(mBunbun), normal, 1.0f, 0.0f);
        sead::Vector3f* velocity = &al::getVelocity(mBunbun);
        al::normalizeOrFront(al::getFrontPtr(mBunbun), *velocity);
        sead::Vector3f* velocityPtr = al::getVelocityPtr(mBunbun);
        velocityPtr->setMul(*velocityPtr, 0.5f);
        isRebound = true;
    }
    return isRebound;
}
