#include "Enemy/KuriboTower.hpp"
#include "Enemy/KuriboTowerChild.hpp"
#include "Enemy/PooSpanner.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/MomentRollBall.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Math/Vector.hpp"
#include "System/PhotoDatabase.hpp"
#include "Types.hpp"

void KuriboTowerChild::exeHipDropPressDown()
{
    sead::Vector3f upDir;
    sead::Vector3f velocity;
    sead::Vector3f toTarget;
    sead::Vector3f targetPos;
    f32 y;
    if (al::isFirstStep(this)) {
        al::tryStartAction(this, "PressDown");
        al::onCollide(this);
    }
    f32 x16 = mTower->calcPressedHeight(this);
    sead::Vector3f* playerTrans = &rp::getPlayerPos();
    f32 targetY = playerTrans->y + x16;
    sead::Vector3f* trans = &al::getTrans(this);
    if (!(targetY < trans->y)) {
        al::setVelocityZero(this);
    } else {
        sead::Vector3f* vector3f3 = &rp::getPlayerPos();
        f32 x22 = vector3f3->x;
        y = vector3f3->y;
        targetPos.z = vector3f3->z;
        targetPos.x = x22;
        targetPos.y = y;
        targetPos.y = y + x16;
        toTarget.setSub(targetPos, al::getTrans(this));
        velocity = toTarget;
        al::parallelizeVec(&velocity, al::getGravity(this), velocity);
        al::setVelocity(this, velocity);
    }
    if (!al::isActionEnd(this)) return;
    al::startHitReactionPressDown(this);
    if (mTower->updateMaxPressedNum() == 1) {
        rp::appearCountUpCoinAbove(this);
    } else {
        sead::Vector3f* gravity = &al::getGravity(this);
        f32 x59 = -gravity->z;
        f32 x60 = -gravity->y;
        upDir.x = -gravity->x;
        upDir.y = x60;
        upDir.z = x59;
        f32 x61 = 0.0f;
        sead::Vector3f* vector3f5 = &al::getTrans(this);
        if (x16 > x61) x61 = 0.1f;
        rp::appearPopCoinsRandom(this, *vector3f5, upDir, 1, x61, false);
    }
    if (mTower->calcPressedNum() == 1) mTower->mMaxPressedNum = 0;
    kill();
}
