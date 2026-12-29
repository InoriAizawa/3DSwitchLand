#include "Boss/PunpunStateMoveJumpStart.hpp"

#include "Boss/PunpunBoomerang.hpp"
#include "Boss/PunpunMovePoint.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Boss/PunpunStateMove.hpp"
#include "Boss/PunpunStateMoveParam.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorOnGroundStep.hpp"
#include "Library/LiveActor/ActorTurnVec.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void PunpunStateMove::exeJumpStart()
{
    sead::Vector3f targetTrans;
    const char* actionName;
    al::LiveActor* actor;
    if (al::isFirstStep((al::IUseNerve*)this)) {
        if (al::isNerve((al::LiveActor*)this, &sPunpunStateMoveNrvJumpStartRecoverShell)) {
            actionName = "JumpStartRecoverShell";
            actor = mActor;
        } else {
            decideNextPoint();
            actionName = "JumpStart";
            actor = mActor;
        }
        al::tryStartAction(actor, actionName);
        PunpunBoomerang* boomerang = mBoomerang;
        boomerang->appear();
        al::tryStartAction(mBoomerang, "JumpStart");
        al::tryStartAction(al::getShadow(mBoomerang, "Body"), "JumpStart");
    }
    targetTrans = (*mCurrentPoint)->mTrans;
    sead::Vector3f* front = al::getFrontPtr(mActor);
    al::turnVecToTarget(mActor, front, targetTrans, *mParam->mTurnSpeed);
    if (al::isActionEnd(mActor)) al::setNerve((al::LiveActor*)this, &sPunpunStateMoveNrvJump);
}

// The point farthest from the player that can be seen on the upper screen.
sead::Vector3f& PunpunStateMove::decideNextPoint()
{
    PunpunMovePoint* currentPoint = *mCurrentPoint;
    sead::Vector3f* playerPos = &rp::getPlayerTrans();
    s32 isFound = 0;
    f32 x = currentPoint->mTrans.x - playerPos->x;
    void** pointPtr = mPoints.mPtrs;
    f32 x2 = currentPoint->mTrans.y - playerPos->y;
    f32 x3 = currentPoint->mTrans.z - playerPos->z;
    f32 x4 = x * x + x2 * x2 + x3 * x3;
    while (pointPtr != &mPoints.mPtrs[mPoints.mPtrNum]) {
        void* ptrs2 = *pointPtr;
        if (field<u8>(ptrs2, 0x1C) != 0 && field<u8>(ptrs2, 0x1D) == 0) {
            sead::Vector3f* vector3f2 = &rp::getPlayerTrans();
            f32 x5 = field<f32>(ptrs2, 0x0) - vector3f2->x;
            f32 x6 = field<f32>(ptrs2, 0x4) - vector3f2->y;
            f32 x7 = field<f32>(ptrs2, 0x8) - vector3f2->z;
            f32 distanceSq = x5 * x5 + x6 * x6 + x7 * x7;
            if (x4 < distanceSq && rp::isInUpperScreen(*(sead::Vector3f*)*pointPtr)) {
                x4 = distanceSq;
                isFound = 1;
                mCurrentPoint = (PunpunMovePoint**)pointPtr;
            }
        }
        pointPtr = &pointPtr[1];
    }
    if (isFound == 0) {
        PunpunMovePoint** oldPoint = mCurrentPoint;
        mCurrentPoint = &oldPoint[1];
        void** ptrs3 = mPoints.mPtrs;
        if ((s32)&oldPoint[1] == (s32)&ptrs3[mPoints.mPtrNum]) mCurrentPoint = (PunpunMovePoint**)ptrs3;
        PunpunMovePoint* currentPoint3 = *mCurrentPoint;
        sead::Vector3f* vector3f3 = &rp::getPlayerTrans();
        f32 x13 = currentPoint3->mTrans.x - vector3f3->x;
        f32 x14 = currentPoint3->mTrans.y - vector3f3->y;
        f32 x15 = currentPoint3->mTrans.z - vector3f3->z;
        void** pointPtr2 = mPoints.mPtrs;
        f32 maxDistanceSq2 = x13 * x13 + x14 * x14 + x15 * x15;
        while (pointPtr2 != &mPoints.mPtrs[mPoints.mPtrNum]) {
            void* ptrs42 = *pointPtr2;
            if (field<u8>(ptrs42, 0x1C) != 0 && field<u8>(ptrs42, 0x1D) == 0 && (s32)oldPoint != (s32)pointPtr2) {
                sead::Vector3f* vector3f4 = &rp::getPlayerTrans();
                f32 x17 = field<f32>(ptrs42, 0x0) - vector3f4->x;
                f32 x18 = field<f32>(ptrs42, 0x4) - vector3f4->y;
                f32 x19 = field<f32>(ptrs42, 0x8) - vector3f4->z;
                f32 distanceSq2 = x17 * x17 + x18 * x18 + x19 * x19;
                if (distanceSq2 > maxDistanceSq2 && rp::isInUpperScreen(*(sead::Vector3f*)*pointPtr2)) {
                    maxDistanceSq2 = distanceSq2;
                    mCurrentPoint = (PunpunMovePoint**)pointPtr2;
                }
            }
            pointPtr2 = &pointPtr2[1];
        }
    }
    return (*mCurrentPoint)->mTrans;
}

void PunpunStateMoveNrvJumpStartRecoverShell::execute(al::NerveKeeper* a1)
{
    ((PunpunStateMove*)a1->mHost)->exeJumpStart();
}
