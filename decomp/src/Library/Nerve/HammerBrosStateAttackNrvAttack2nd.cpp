#include "Library/Nerve/HammerBrosStateAttackNrvAttack2nd.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/HammerBrosStateAttack.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorTurnToTarget.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/HammerBrosStateAttackNrvAttack.hpp"
#include "Library/Nerve/HammerBrosStateAttackNrvAttackEnd.hpp"
#include "Library/Nerve/HammerBrosStateAttackParam.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Raw.hpp"
#include "Sequence/CourseSelectStateStartFunction.hpp"
#include "Types.hpp"

void HammerBrosStateAttack::exeAttack()
{
    sead::Vector3f frontDir;
    al::LiveActor* hammer;
    HammerBrosStateAttackNrvAttackEnd* nextNerve;
    bool isFirstHammer = al::isNerve((al::LiveActor*)this, &sHammerBrosStateAttackNrvAttack);
    BrosWeaponHolder* hammerHolder = mHammerHolder;
    s32 weaponNum = hammerHolder->mWeaponNum;
    if (!isFirstHammer) {
        if ((u32)weaponNum > 1) {
            hammer = hammerHolder->mWeapons[1];
            goto L13;
        }
    } else if (weaponNum != 0) {
        hammer = *hammerHolder->mWeapons;
        goto L13;
    }
    hammer = NULL;
L13:;
    hammer->appear();
    if (al::isFirstStep((al::IUseNerve*)this)) {
        al::tryStartAction(mActor, "Attack");
        al::tryStartAction(hammer, "Attack");
    }
    sead::Vector3f* playerPos = &rp::getPlayerTrans();
    al::turnToTarget(mActor, *playerPos, *mParam->mTurnSpeed);
    if (al::isGreaterEqualStep((al::IUseNerve*)this, *mParam->mReleaseStep)) {
        sead::Vector3f* targetPos = &rp::getPlayerTrans();
        s32 targetX = bits(targetPos->x);
        s32 targetY = bits(targetPos->y);
        field<s32>(hammer, 0x8C) = bits(targetPos->z);
        field<s32>(hammer, 0x84) = targetX;
        field<s32>(hammer, 0x88) = targetY;
        al::calcFrontDir(&frontDir, mActor);
        al::updatePoseQuat(hammer, al::getQuat(mActor));
        vcall<void>(hammer, 0x64, (s32)&sead::Vector3f::zero, (s32)&sead::Quatf::unit, (s32)&sead::Vector3f::zero);
        if (al::isNerve((al::LiveActor*)this, &sHammerBrosStateAttackNrvAttack)) {
            nextNerve = &sHammerBrosStateAttackNrvAttackEnd;
        } else {
            nextNerve = (HammerBrosStateAttackNrvAttackEnd*)&sHammerBrosStateAttackNrvAttack2ndEnd;
        }
        al::setNerve((al::LiveActor*)this, nextNerve);
    }
}

void HammerBrosStateAttackNrvAttack2nd::execute(al::NerveKeeper* a1)
{
    ((HammerBrosStateAttack*)a1->mHost)->exeAttack();
}
