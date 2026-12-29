#include "Enemy/KuriboTowerReflect.hpp"

#include "Enemy/KuriboTower.hpp"
#include "Enemy/KuriboTowerStack.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/LiveActor/ActorSight.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetControl.hpp"
#include "Types.hpp"

void KuriboTower::reflectAtWall(al::LiveActor* child)
{
    sead::Vector3f sideOffset5;
    sead::Vector3f vector8;
    sead::Vector3f sideOffset4;
    sead::Vector3f vector7;
    sead::Vector3f otherSideOffset;
    sead::Vector3f otherFrontOffset;
    sead::Vector3f sideOffset3;
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f sideOffset2;
    sead::Vector3f otherUpDir;
    sead::Vector3f otherCheckPos;
    sead::Vector3f otherReflectDir;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    sead::Vector3f sideOffset;
    sead::Vector3f checkPos;
    sead::Vector3f upDir;
    sead::Vector3f sideDir;
    sead::Vector3f reflectDir;
    sead::Vector3f frontOffset;
    f32 y;
    f32 z;
    bool isCheckWall = mIsCheckWall;
    if (isCheckWall) {
        KuriboTowerStack* stack = mStack;
        if (stack && stack->mTopIndex + 1 > 1) {
            al::calcSideDir(&sideDir, child);
            KuriboTowerStack* stack2 = mStack;
            if (stack2) stack2 = (KuriboTowerStack*)(stack2->mTopIndex + 1);
            sead::Vector3f* gravity = &al::getGravity(child);
            f32 x9 = -gravity->y;
            f32 x10 = -gravity->z;
            upDir.x = -gravity->x;
            upDir.y = x9;
            upDir.z = x10;
            sead::Vector3f* front = &al::getFront(child);
            sead::Vector3f* trans = &al::getTrans(child);
            sideOffset.setMul(sideDir, 30.0f);
            vector2 = sideOffset;
            sideOffset2.setAdd(*trans, vector2);
            checkPos = sideOffset2;
            if (isHitWall(checkPos, *front, upDir, 70.0f, -50.0f, (f32)(s32)stack2 * 110.0f)) {
                frontOffset.setMul(al::getFront(child), 70.0f);
                y = frontOffset.y;
                z = frontOffset.z;
                vector.x = frontOffset.x;
                vector.y = y;
                vector.z = z;
                vector3.setMul(sideDir, 30.0f);
                sideOffset3 = vector3;
                vector6.setAdd(vector, sideOffset3);
                reflectDir = vector6;
                if (!al::normalizeOrZero(&reflectDir)) {
                    sead::Vector3f* velocity = al::getVelocityPtr(child);
                    al::verticalizeVec(velocity, reflectDir, *velocity);
                    reflectDir.setMul(reflectDir, -1.0f);
                    al::addVelocity(child, reflectDir);
                }
            }
            KuriboTowerStack* stack3 = mStack;
            if (stack3) stack3 = (KuriboTowerStack*)(stack3->mTopIndex + 1);
            sead::Vector3f* otherGravity = &al::getGravity(child);
            f32 x63 = -otherGravity->x;
            f32 x64 = -otherGravity->y;
            otherUpDir.z = -otherGravity->z;
            otherUpDir.x = x63;
            otherUpDir.y = x64;
            sead::Vector3f* otherFront = &al::getFront(child);
            sead::Vector3f* otherTrans = &al::getTrans(child);
            otherSideOffset.setMul(sideDir, 30.0f);
            vector5 = otherSideOffset;
            sideOffset4.setSub(*otherTrans, vector5);
            otherCheckPos = sideOffset4;
            if (isHitWall(otherCheckPos, *otherFront, otherUpDir, 70.0f, -50.0f, (f32)(s32)stack3 * 110.0f)) {
                otherFrontOffset.setMul(al::getFront(child), 70.0f);
                f32 y2 = otherFrontOffset.y;
                f32 z2 = otherFrontOffset.z;
                sideOffset5.x = otherFrontOffset.x;
                sideOffset5.y = y2;
                sideOffset5.z = z2;
                vector7.setMul(sideDir, 30.0f);
                vector4 = vector7;
                vector8.setSub(sideOffset5, vector4);
                otherReflectDir = vector8;
                if (!al::normalizeOrZero(&otherReflectDir)) {
                    sead::Vector3f* otherVelocity = al::getVelocityPtr(child);
                    al::verticalizeVec(otherVelocity, otherReflectDir, *otherVelocity);
                    otherReflectDir.setMul(otherReflectDir, -1.0f);
                    al::addVelocity(child, otherReflectDir);
                }
            }
        }
        isCheckWall = false;
    }
}

bool rp::isFindPlayer(al::LiveActor* actor, const sead::Vector3f& front, WalkerStateParam* param)
{
    bool isFind;
    f32 findDistance = param->mFindDistance;
    sead::Vector3f* playerTrans = &rp::getPlayerPos();
    sead::Vector3f* trans = &al::getTrans(actor);
    f32 diffX = playerTrans->x - trans->x;
    f32 diffY = playerTrans->y - trans->y;
    f32 x3 = playerTrans->z - trans->z;
    if (!(findDistance * findDistance > diffX * diffX + diffY * diffY + x3 * x3)) {
        sead::Vector3f* sightTarget = &rp::getPlayerPos();
        isFind = al::isInSightFan(actor, *sightTarget, front, param->mSightDistance, param->mSightDegreeH, param->mSightDegreeV);
        if (!isFind) return isFind;
    }
    isFind = true;
    return isFind;
}

bool KuriboTower::isExistArea()
{
    s32 areaGroup = (s32)mAreaGroup;
    if (areaGroup != 0) areaGroup = 1;
    return areaGroup;
}
