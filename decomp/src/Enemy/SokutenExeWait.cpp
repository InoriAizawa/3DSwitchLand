#include "Enemy/Sokuten.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Math/QuatAxes.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/SokutenNrvFlip.hpp"
#include "Library/Nerve/SokutenNrvJump.hpp"
#include "Library/Nerve/SokutenNrvStop.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/StaticInitializersBubble.hpp"
#include "Types.hpp"

void Sokuten::exeWait()
{
    sead::Vector3f axisY;
    sead::Vector3f axisX;
    sead::Vector3f axisZ;
    s32 dirWork[4];
    s32 nextGridX;
    sead::Quatf* jumpStartQuat;
    sead::Vector3f* frontDir;
    sead::Vector3f* upDir;
    bool isFirst = al::isFirstStep(this);
    if (isFirst) al::tryStartAction(this, mIsTop ? "WaitTop" : "WaitBottom");
    bool isWaitEnd = al::isGreaterStep(this, 0x19);
    if (!isWaitEnd) return;
    s32 dir = mDir;
    bool isOnRail = al::isExistRail(this);
    if (!isOnRail) {
        s32 minGridX = mMinGridX;
        s32 maxGridX = mMaxGridX;
        if (minGridX == maxGridX) goto L73;
        s32 gridX = mGridPos.mX;
        if (mDir == 0) {
            if (gridX >= maxGridX) {
                mDir = 2;
                mNextGridPos.mX = gridX - 1;
                goto L37;
            }
            nextGridX = gridX + 1;
        } else {
            if (gridX <= minGridX) {
                mDir = 0;
                mNextGridPos.mX = gridX + 1;
                goto L37;
            }
            nextGridX = gridX - 1;
        }
        mNextGridPos.mX = nextGridX;
    } else {
        bool isFoundOnRail = findNextGridPosOnRail();
        if (!isFoundOnRail) goto L73;
    }
L37:;
    if (mDir == dir) {
        al::setNerve(this, &sSokutenNrvFlip);
        return;
    }
    al::calcQuatAxes(mInitQuat, &axisX, &axisY, &axisZ);
    if (dir == 0) {
        mJumpStartQuat = mInitQuat;
    } else if (dir == 1) {
        al::makeQuatUpFront(&mJumpStartQuat, axisY, axisX);
    } else {
        if (dir == 2) {
            f32 frontY = -axisZ.y;
            f32 frontZ = -axisZ.z;
            frontDir = (sead::Vector3f*)dirWork;
            upDir = &axisY;
            field<f32>(dirWork, 0x0) = -axisZ.x;
            field<f32>(dirWork, 0x4) = frontY;
            field<f32>(dirWork, 0x8) = frontZ;
            jumpStartQuat = &mJumpStartQuat;
        } else {
            if (dir != 3) goto L69;
            frontDir = (sead::Vector3f*)dirWork;
            upDir = &axisY;
            jumpStartQuat = &mJumpStartQuat;
            f32 sideZ = -axisX.z;
            f32 sideY = -axisX.y;
            field<f32>(dirWork, 0x0) = -axisX.x;
            field<f32>(dirWork, 0x4) = sideY;
            field<f32>(dirWork, 0x8) = sideZ;
        }
        al::makeQuatUpFront(jumpStartQuat, *upDir, *frontDir);
    }
L69:;
    al::setNerve(this, &sSokutenNrvJump);
    return;
L73:;
    al::setNerve(this, &sSokutenNrvStop);
}
