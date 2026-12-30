#include "Enemy/GessoParts.hpp"

#include "Enemy/EnemyAttackUnlessTrampled.hpp"
#include "Enemy/EnemyBlowDownMsg.hpp"
#include "Enemy/EnemyStateBlowDown.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/Gesso.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/Indy.hpp"
#include "Enemy/KuriboTail.hpp"
#include "Enemy/RailPointList.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemAppearCoinByBlowDown.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Clipping/ViewGroupHolder.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsg41.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/GessoNrvAttack.hpp"
#include "Library/Nerve/GessoNrvAttackEnd.hpp"
#include "Library/Nerve/GessoNrvAttackHitCeiling.hpp"
#include "Library/Nerve/GessoNrvAttackSign.hpp"
#include "Library/Nerve/GessoNrvBlowDown.hpp"
#include "Library/Nerve/GessoNrvChase.hpp"
#include "Library/Nerve/GessoNrvPressDown.hpp"
#include "Library/Nerve/GessoNrvReaction.hpp"
#include "Library/Nerve/GessoNrvRecover.hpp"
#include "Library/Nerve/GessoNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementObjectName.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/PropellerBlock.hpp"
#include "MapObj/TreeAExeReaction.hpp"
#include "Math/Vector.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Player/PlayerTrampleMsg.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersPoo.hpp"
#include "Types.hpp"

void GessoNrvRecover::execute(al::NerveKeeper* a1)
{
    ((Gesso*)a1->mHost)->exeRecover();
}

bool Gesso::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    if (!mFlags.mIsDead) {
        if (!al::tryReceiveMsgPushAndAddVelocity(this, msg, other, self, 0.05f)) {
            if (al::isNerve(this, &sGessoNrvPressDown) || al::isNerve(this, &sGessoNrvBlowDown) || !al::isSensorName(self, "Body") || al::isNerve(this, &sGessoNrvAttack)) return false;
            if (!rp::isMsgPlayerTrample(msg, other, self) && !rp::isMsgPlayerHipDropAll(msg)) {
                if (!rp::tryReceiveMsgBlowDown(msg, other, self, mBlowDownState, &sGessoNrvBlowDown)) return false;
            } else if (!rp::isMsgPlayerHipDropAll(msg)) {
                if (!al::isNerve(this, &sGessoNrvReaction)) {
                    rp::startHitReactionAttackerByMsg(msg, self, other);
                    al::setNerve(this, &sGessoNrvReaction);
                }
            } else {
                rp::startHitReactionAttackerByMsg(msg, self, other);
                al::setNerve(this, &sGessoNrvPressDown);
            }
        }
        return true;
    }
    return false;
}

void Gesso::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (!mFlags.mIsDead && !al::isNerve(this, &sGessoNrvPressDown) && !al::isNerve(this, &sGessoNrvBlowDown)) {
        if (al::isSensorName(self, "Body") && al::isSensorEnemy(other)) {
            al::sendMsgPushAndKillVelocityToTarget(this, self, other);
            return;
        }
        if (al::isSensorName(self, "Attack") && al::isSensorPlayer(other)) {
            al::sendMsg41(other, self);
            if (rp::sendMsgEnemyAttackUnlessTrampled(other, self) && !al::isNerve(this, &sGessoNrvAttack)) al::setNerve(this, &sGessoNrvAttackEnd);
        }
    }
}

void Gesso::init(const al::ActorInitInfo& info)
{
    al::initActorWithArchiveName(this, info, "Gesso", NULL);
    al::initNerve(this, &sGessoNrvWait, 1);
    sead::Vector3f* trans = &al::getTrans(this);
    mInitTrans.x = trans->x;
    mInitTrans.y = trans->y;
    mInitTrans.z = trans->z;
    al::calcFrontDirByQuat(&mFront, al::getQuat(this));
    if (al::isObjectName(info, "GessoAir")) {
        mIsInAir = true;
    } else {
        al::setEffectInWater(&((al::IUseEffectKeeper&)*this), true);
    }
    EnemyStateBlowDown* blowDownState = new EnemyStateBlowDown(this, &sGessoBlowDownParam, NULL, false);
    mBlowDownState = blowDownState;
    al::initNerveState(this, (al::NerveStateBase*)blowDownState, &sGessoNrvBlowDown, "state:BlowDown");
    al::AreaObjGroup* areaObjGroup = al::createLinkAreaGroup(this, info, NULL, "\216\161\213\237\203\107\203\212\203\101\203\117\203\213\201\133\203\166" /* 子供エリアグループ */, "\216\161\213\237\203\107\203\212\203\101" /* 子供エリア */);
    mAreaObjGroup = areaObjGroup;
    if (areaObjGroup && areaObjGroup->mAreaObjNum > 0) {
        al::AreaObj* areaObj = areaObjGroup->getAreaObj(0);
        mAreaObj = areaObj;
        al::tryGetTrans(&mAreaTrans, *areaObj->mPlacementInfo);
    }
    rp::initItemCoin(this, info, 1);
    makeActorAppeared();
}

void GessoNrvWait::execute(al::NerveKeeper* a1)
{
    ((Gesso*)a1->mHost)->exeWait();
}

void GessoNrvChase::execute(al::NerveKeeper* a1)
{
    ((Gesso*)a1->mHost)->exeChase();
}

void GessoNrvAttack::execute(al::NerveKeeper* a1)
{
    ((Gesso*)a1->mHost)->exeAttack();
}

Gesso::Gesso(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    f32 y;
    f32 z;
    f32 x5 = flt((s32)data_004305D8);
    f32 x6 = data_004305DC;
    mUp.x = sead::Vector3f::ey.x;
    mUp.y = x5;
    mUp.z = x6;
    y = sead::Vector3f::zero.y;
    z = sead::Vector3f::zero.z;
    mInitTrans.x = sead::Vector3f::zero.x;
    mInitTrans.y = y;
    mInitTrans.z = z;
    f32 y2 = sead::Vector3f::ez.y;
    f32 z2 = sead::Vector3f::ez.z;
    mFront.x = sead::Vector3f::ez.x;
    mFront.y = y2;
    mFront.z = z2;
    mAreaObjGroup = NULL;
    mAreaObj = NULL;
    f32 y3 = sead::Vector3f::zero.y;
    f32 z3 = sead::Vector3f::zero.z;
    mAreaTrans.x = sead::Vector3f::zero.x;
    mAreaTrans.y = y3;
    mAreaTrans.z = z3;
    f32 y4 = sead::Vector3f::zero.y;
    f32 z4 = sead::Vector3f::zero.z;
    mAreaNearestPos.x = sead::Vector3f::zero.x;
    mAreaNearestPos.y = y4;
    mAreaNearestPos.z = z4;
    mBlowDownState = NULL;
    mIsInAir = false;
}

void GessoNrvBlowDown::execute(al::NerveKeeper* a1)
{
    Gesso* host = (Gesso*)a1->mHost;
    if (!al::updateNerveState(host)) return;
    rp::appearCoinByBlowDown(host, host->mBlowDownState);
    host->kill();
}

void GessoNrvReaction::execute(al::NerveKeeper* a1)
{
    Gesso* host = (Gesso*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::setVelocityZero(host);
        al::tryStartAction(host, "Reaction");
    }
    host->updateVelocity();
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sGessoNrvRecover);
}

void GessoNrvAttackEnd::execute(al::NerveKeeper* a1)
{
    Gesso* host = (Gesso*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "AttackEnd");
    host->updateVelocity();
    sead::Vector3f* trans = &al::getTrans(host);
    al::AreaObj* areaObj = al::tryFindAreaObj(host->mAreaObjGroup, *trans);
    if (areaObj) host->mAreaObj = areaObj;
    al::keepInArea(&host->mAreaNearestPos, host, host->mAreaObjGroup, host->mAreaObj);
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sGessoNrvRecover);
}

void GessoNrvPressDown::execute(al::NerveKeeper* a1)
{
    Gesso* host = (Gesso*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::setVelocityZero(host);
        al::invalidateClipping(host);
        al::tryStartAction(host, "PressDown");
    }
    rp::tryAppearCountUpCoinAtStep7(host);
    if (!al::isActionEnd(host)) return;
    al::startHitReactionDeath(host);
    host->kill();
}

void GessoNrvAttackSign::execute(al::NerveKeeper* a1)
{
    Gesso* host = (Gesso*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "AttackSign");
    host->updateVelocity();
    if (!al::isActionEnd(host) && !al::isGreaterStep(host, 0x2D)) return;
    al::setNerve(host, &sGessoNrvAttack);
}

void GessoNrvAttackHitCeiling::execute(al::NerveKeeper* a1)
{
    Gesso* host = (Gesso*)a1->mHost;
    if (al::isFirstStep(host)) {
        if (!al::isSklAnimPlaying(host, "Attack", 0)) al::tryStartAction(host, "Attack");
        al::setVelocityZero(host);
    }
    if (!al::isGreaterStep(host, 5)) return;
    al::setNerve(host, &sGessoNrvAttackEnd);
}
