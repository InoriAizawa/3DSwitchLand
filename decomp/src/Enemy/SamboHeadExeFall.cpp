#include "Enemy/SamboBody.hpp"
#include "Enemy/SamboHead.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/SamboHeadNrvLand.hpp"
#include "MapObj/NoteObj.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"

void SamboHead::exeFall()
{
    s32 poseWork[6];
    if (al::isFirstStep(this)) {
        s32 i = 0;
        if (mBodyNum > 0) {
            while (!mBodies[i]->isBlowDown()) {
                i++;
                if (mBodyNum <= i) goto L38;
            }
            mLandBodyIndex = -1;
            s32 upperIndex = i + 1;
            while (mBodyNum > upperIndex) {
                if (!mBodies[upperIndex]->isBlowDownOrDead()) {
                    if (mLandBodyIndex == -1) mLandBodyIndex = upperIndex;
                    field<f32>(poseWork, 0xC) = 0.0f;
                    field<f32>(poseWork, 0x10) = 20.0f;
                    field<f32>(poseWork, 0x14) = 0.0f;
                    al::setVelocity(mBodies[upperIndex], *(sead::Vector3f*)((s32)poseWork + 0xC));
                }
                upperIndex++;
            }
            field<f32>(poseWork, 0x0) = 0.0f;
            field<f32>(poseWork, 0x4) = 20.0f;
            field<f32>(poseWork, 0x8) = 0.0f;
            al::setVelocity(this, *(sead::Vector3f*)poseWork);
        }
    }
L38:;
    for (s32 j = 0; mBodyNum > j; j++) {
        if (!mBodies[j]->isBlowDownOrDead()) al::addVelocityToGravity(mBodies[j], 2.2f);
    }
    al::addVelocityToGravity(this, 2.2f);
    sead::Vector3f* trans = &al::getTrans(this);
    f32 headY = trans->y;
    if (!al::isExistRail(this)) {
        al::setTrans(this, mInitTrans);
        sead::Quatf* quat = &al::getQuat(this);
        s32 quatX = bits(quat->x);
        s32 quatY = bits(quat->y);
        s32 quatZ = bits(quat->z);
        field<s32>(poseWork, 0xC) = bits(quat->w);
        field<s32>(poseWork, 0x0) = quatX;
        field<s32>(poseWork, 0x4) = quatY;
        field<s32>(poseWork, 0x8) = quatZ;
        al::connectPoseQT(this, mMtxConnector);
        al::setQuat(this, *(sead::Quatf*)poseWork);
    }
    sead::Vector3f* curTrans = &al::getTrans(this);
    f32 baseX = curTrans->x;
    f32 baseY = curTrans->y;
    f32 baseZ = curTrans->z;
    if (al::isExistRail(this)) {
        sead::Vector3f* railPos = &al::getRailPos(this);
        baseY = railPos->y;
    }
    s32 aliveNum = 0;
    s32 bodyIndex = aliveNum;
    if (mBodyNum > 0) {
        do {
            if (!mBodies[bodyIndex]->isBlowDownOrDead()) {
                sead::Vector3f* bodyTrans = &al::getTrans(mBodies[bodyIndex]);
                if (bodyTrans->y < baseY + (20.0f + (f32)aliveNum * 115.0f)) {
                    sead::Vector3f* bodyVelocity = &al::getVelocity(mBodies[bodyIndex]);
                    if (bodyVelocity->y < 0.0f) {
                        al::setVelocityZero(mBodies[bodyIndex]);
                        al::setTrans(mBodies[bodyIndex], baseX, baseY + (f32)aliveNum * 115.0f, baseZ);
                    }
                }
                aliveNum++;
            }
            bodyIndex++;
        } while (mBodyNum > bodyIndex);
    }
    sead::Vector3f* headTransZ = &al::getTrans(this);
    f32 headZ = headTransZ->z;
    sead::Vector3f* headTransX = &al::getTrans(this);
    al::setTrans(this, headTransX->x, headY, headZ);
    sead::Vector3f* headTrans = &al::getTrans(this);
    if (headTrans->y < baseY + (20.0f + (f32)aliveNum * 115.0f)) {
        sead::Vector3f* headVelocity = &al::getVelocity(this);
        if (headVelocity->y < 0.0f) {
            al::setVelocityZero(this);
            al::setTrans(this, baseX, baseY + (f32)aliveNum * 115.0f, baseZ);
            al::tryStartAction(this, "Land");
            al::setNerve(this, &sSamboHeadNrvLand);
            for (s32 m = 0; mBodyNum > m; m++) {
                if (!mBodies[m]->isBlowDownOrDead()) {
                    al::setVelocityZero(mBodies[m]);
                    mBodies[m]->startLand();
                }
            }
        }
    }
    sead::Vector3f* lastTrans = &al::getTrans(this);
    mPrevTrans.x = lastTrans->x;
    mPrevTrans.y = lastTrans->y;
    mPrevTrans.z = lastTrans->z;
}
