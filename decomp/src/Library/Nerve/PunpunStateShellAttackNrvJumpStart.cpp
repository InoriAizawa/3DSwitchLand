#include "Library/Nerve/PunpunStateShellAttackNrvJumpStart.hpp"

#include "Boss/PunpunMovePoint.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Boss/PunpunStateShellAttack.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/PartsModel.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PunpunStateShellAttackNrvJump.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void PunpunStateShellAttack::selectNearestPoint()
{
    f32 y;
    PunpunMovePoint* currentPoint = *mCurrentPoint;
    sead::Vector3f* vector3f = &rp::getPlayerTrans();
    f32 x = currentPoint->mTrans.x - vector3f->x;
    f32 x2 = currentPoint->mTrans.y - vector3f->y;
    f32 x3 = currentPoint->mTrans.z - vector3f->z;
    PunpunMovePoint** pointIter = mPoints.ptrs();
    f32 x4 = __builtin_sqrtf(x * x + x2 * x2 + x3 * x3);
    while (pointIter != &mPoints.ptrs()[mPoints.mPtrNum]) {
        PunpunMovePoint* point = *pointIter;
        if (point->mIsEnable) {
            sead::Vector3f* vector3f2 = &rp::getPlayerTrans();
            f32 x5 = point->mTrans.x - vector3f2->x;
            f32 x6 = point->mTrans.y - vector3f2->y;
            f32 x7 = point->mTrans.z - vector3f2->z;
            f32 distance = __builtin_sqrtf(x5 * x5 + x6 * x6 + x7 * x7);
            if (x4 > distance) {
                x4 = distance;
                mCurrentPoint = pointIter;
            }
        }
        pointIter = &pointIter[1];
    }
    PunpunMovePoint* nearestPoint = *mCurrentPoint;
    f32 x9 = nearestPoint->mTrans.x;
    y = nearestPoint->mTrans.y;
    mTarget.z = nearestPoint->mTrans.z;
    mTarget.x = x9;
    mTarget.y = y;
}

void PunpunStateShellAttackNrvJumpStart::execute(al::NerveKeeper* a1)
{
    PunpunStateShellAttack* host = (PunpunStateShellAttack*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        al::tryStartAction(host->mShell, "JumpStart");
        bool v4 = host->mIsUsePoints;
        host->mAttackNum++;
        if (!v4) {
            sead::Vector3f* vector3f = &rp::getPlayerTrans();
            f32 x9 = vector3f->x;
            f32 y = vector3f->y;
            host->mTarget.z = vector3f->z;
            host->mTarget.x = x9;
            host->mTarget.y = y;
        } else {
            host->selectNearestPoint();
        }
    }
    host->updateSpin();
    if (!al::isActionEnd(host->mShell)) return;
    al::setNerve((al::LiveActor*)host, &sPunpunStateShellAttackNrvJump);
}
