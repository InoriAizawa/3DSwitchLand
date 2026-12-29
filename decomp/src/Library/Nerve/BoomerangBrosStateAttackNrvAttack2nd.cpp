#include "Library/Nerve/BoomerangBrosStateAttackNrvAttack2nd.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/BoomerangBrosStateAttack.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorTurnToTarget.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/BoomerangBrosStateAttackNrvAttack.hpp"
#include "Library/Nerve/BoomerangBrosStateAttackNrvAttackEnd.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Raw.hpp"
#include "Sequence/CourseSelectStateStartFunction.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"

void BoomerangBrosStateAttack::exeAttack()
{
    sead::Vector3f vector12;
    sead::Vector3f vector11;
    sead::Vector3f vector10;
    sead::Vector3f vector9;
    sead::Vector3f vector8;
    sead::Vector3f vector7;
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f throwPos;
    sead::Vector3f velocity;
    sead::Vector3f frontDir;
    sead::Vector3f upDir;
    sead::Vector3f sideDir;
    sead::Vector3f vector;
    al::LiveActor* boomerang;
    BoomerangBrosStateAttackNrvAttackEnd* nextNerve;
    bool isFirstThrow = al::isNerve((al::LiveActor*)this, &sBoomerangBrosStateAttackNrvAttack);
    BrosWeaponHolder* boomerangHolder = mBoomerangHolder;
    s32 weaponNum = boomerangHolder->mWeaponNum;
    if (!isFirstThrow) {
        if ((u32)weaponNum > 1) {
            boomerang = boomerangHolder->mWeapons[1];
            goto L13;
        }
    } else if (weaponNum != 0) {
        boomerang = *boomerangHolder->mWeapons;
        goto L13;
    }
    boomerang = NULL;
L13:;
    boomerang->appear();
    if (al::isFirstStep((al::IUseNerve*)this)) {
        al::tryStartAction(mActor, "Attack");
        al::tryStartAction(boomerang, "Attack");
    }
    sead::Vector3f* vector3f = &rp::getPlayerTrans();
    al::turnToTarget(mActor, *vector3f, *mParam->mTurnSpeed);
    if (al::isGreaterEqualStep((al::IUseNerve*)this, *mParam->mReleaseStep)) {
        al::calcFrontDir(&frontDir, mActor);
        al::updatePoseQuat(boomerang, sead::Quatf::unit);
        al::calcUpDir(&upDir, mActor);
        al::calcSideDir(&sideDir, mActor);
        sead::Vector3f* vector3f2 = &al::getTrans(mActor);
        vector.setMul(frontDir, *mParam->mThrowOffsetFront);
        vector3 = vector;
        vector7.setAdd(*vector3f2, vector3);
        vector4 = vector7;
        vector8.setMul(upDir, *mParam->mThrowOffsetUp);
        vector2 = vector8;
        vector9.setAdd(vector4, vector2);
        vector5 = vector9;
        vector10.setMul(sideDir, *mParam->mThrowOffsetSide);
        vector6 = vector10;
        vector11.setAdd(vector5, vector6);
        throwPos = vector11;
        f32 boomerangSpeed = *mParam->mBoomerangSpeed;
        vector12.setMul(frontDir, boomerangSpeed);
        velocity = vector12;
        vcall<void>(boomerang, 0x64, (s32)&throwPos, (s32)&sead::Quatf::unit, (s32)&velocity, boomerangSpeed);
        if (al::isNerve((al::LiveActor*)this, &sBoomerangBrosStateAttackNrvAttack)) {
            nextNerve = &sBoomerangBrosStateAttackNrvAttackEnd;
        } else {
            nextNerve = (BoomerangBrosStateAttackNrvAttackEnd*)&sBoomerangBrosStateAttackNrvAttack2ndEnd;
        }
        al::setNerve((al::LiveActor*)this, nextNerve);
    }
}

void BoomerangBrosStateAttackNrvAttack2nd::execute(al::NerveKeeper* a1)
{
    ((BoomerangBrosStateAttack*)a1->mHost)->exeAttack();
}
