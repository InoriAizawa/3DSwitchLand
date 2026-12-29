#include "Boss/KoopaStateCreate.hpp"

#include "Boss/Koopa.hpp"
#include "Boss/KoopaMovePointInit.hpp"
#include "Boss/KoopaMovePointSearch.hpp"
#include "Boss/KoopaParts2.hpp"
#include "Boss/KoopaStateDemoBattleEnd.hpp"
#include "Boss/KoopaStateDemoBattleMiddle.hpp"
#include "Boss/KoopaStateDemoBattleStart.hpp"
#include "Boss/KoopaStateDemoBlowDamage.hpp"
#include "Boss/KoopaStateFire.hpp"
#include "Boss/KoopaStateJump.hpp"
#include "Boss/KoopaStateTailAttack.hpp"
#include "Boss/KoopaStateTurnJump.hpp"
#include "Enemy/RailPointList.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorSight.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "MapObj/KoopaSwitch.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Raw.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

bool Koopa::isPlayerInTailRange()
{
    sead::Vector3f frontDir;
    al::calcFrontDir(&frontDir, this);
    return al::isInSightFan(this, rp::getPlayerPos(), frontDir, 550.0f, 120.0f, 120.0f);
}

bool Koopa::isPlayerOnSwitchSide()
{
    s32 vectors[10];
    s32 switchAreaId;
    s32 isSwitchSide;
    sead::Vector3f* switchTrans = &al::getTrans(mParts->mSwitch);
    al::AreaObj* areaObj = al::tryFindAreaObj(mAreaGroup, *switchTrans);
    s32 koopaAreaId = -1;
    if (!areaObj) {
        switchAreaId = koopaAreaId;
    } else {
        switchAreaId = al::getAreaObjArg0(areaObj);
    }
    KoopaMovePointKeeper* movePointKeeper = mMovePointKeeper;
    if (movePointKeeper->mPointIndex != -1) {
        KoopaMovePoint* currentPoint = movePointKeeper->getCurrentPoint();
        koopaAreaId = currentPoint->mAreaId;
    }
    if (switchAreaId != koopaAreaId) {
        KoopaSwitch* switchActor = mParts->mSwitch;
        if (!switchActor) {
            sead::Vector3f* vector3f2 = &al::getTrans(this);
            ((sead::Vector3f*)((s32)vectors + 0x18))->setSub(*vector3f2, rp::getPlayerPos());
            copy<3>((void*)((s32)vectors + 0xC), (void*)((s32)vectors + 0x18));
            al::normalize((sead::Vector3f*)vectors, *(sead::Vector3f*)((s32)vectors + 0xC));
        } else {
            sead::Vector3f* vector3f3 = &al::getTrans(switchActor);
            ((sead::Vector3f*)((s32)vectors + 0x18))->setSub(*vector3f3, al::getTrans(this));
            copy<3>((void*)((s32)vectors + 0xC), (void*)((s32)vectors + 0x18));
            al::normalize((sead::Vector3f*)vectors, *(sead::Vector3f*)((s32)vectors + 0xC));
        }
        sead::Vector3f* vector3f4 = &al::getTrans(this);
        ((sead::Vector3f*)((s32)vectors + 0xC))->setSub(*vector3f4, rp::getPlayerPos());
        if (field<f32>(vectors, 0xC) * field<f32>(vectors, 0x0) + field<f32>(vectors, 0x10) * field<f32>(vectors, 0x4) + field<f32>(vectors, 0x14) * field<f32>(vectors, 0x8) < 0.0f) {
            isSwitchSide = 1;
            return isSwitchSide;
        }
    }
    isSwitchSide = 0;
    return isSwitchSide;
}

al::NerveStateBase* rp::createKoopaStateTailAttack(Koopa* koopa)
{
    return (al::NerveStateBase*)new KoopaStateTailAttack(koopa);
}

void Koopa::prepareBattle()
{
    al::invalidateClipping(this);
    al::onDrawClipping(this);
    al::invalidateHitSensor(this, "Tail");
    al::tryStartAction(this, "Wait");
    al::hideModel(this);
    al::offCollide(this);
}

al::NerveStateBase* rp::createKoopaStateTurnJump(Koopa* koopa)
{
    return (al::NerveStateBase*)new KoopaStateTurnJump(koopa);
}

al::NerveStateBase* rp::createKoopaStateJump(Koopa* koopa)
{
    return (al::NerveStateBase*)new KoopaStateJump(koopa);
}

al::NerveStateBase* rp::createKoopaStateFireNear(Koopa* koopa)
{
    return (al::NerveStateBase*)new KoopaStateFire(koopa, true, (sead::Vector3f*)field<s32>(koopa->mParts, 0x1C));
}

al::NerveStateBase* rp::createKoopaStateFireLong(Koopa* koopa)
{
    return (al::NerveStateBase*)new KoopaStateFire(koopa, false, (sead::Vector3f*)field<s32>(koopa->mParts, 0x1C));
}

al::NerveStateBase* rp::createKoopaStateDemoBattleEnd(Koopa* koopa)
{
    return (al::NerveStateBase*)new KoopaStateDemoBattleEnd(koopa);
}

al::NerveStateBase* rp::createKoopaStateDemoBattleMiddle(Koopa* koopa)
{
    return (al::NerveStateBase*)new KoopaStateDemoBattleMiddle(koopa);
}

al::NerveStateBase* rp::createKoopaStateDemoBattleStart(Koopa* koopa)
{
    return (al::NerveStateBase*)new KoopaStateDemoBattleStart(koopa);
}
