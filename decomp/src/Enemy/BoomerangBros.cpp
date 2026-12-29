#include "Enemy/BoomerangBros.hpp"

#include "Area/SoundEmitAreaParts.hpp"
#include "Boss/BunbunStateBattleExeDown.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/BoomerangBrosBoomerang.hpp"
#include "Enemy/BoomerangBrosFunctor.hpp"
#include "Enemy/BoomerangBrosStateAttack.hpp"
#include "Enemy/BrosStateAppear.hpp"
#include "Enemy/BrosStateMove.hpp"
#include "Enemy/EnemyBlowDownMsg.hpp"
#include "Enemy/EnemyCounter.hpp"
#include "Enemy/EnemyMsgUtil.hpp"
#include "Enemy/EnemyStateBlowDown.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/EnemyStatePressDown.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/Indy.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Enemy/TeresaParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemAppearBoomerangFlowerPopUpAbove.hpp"
#include "Item/ItemAppearCountUpCoinThree.hpp"
#include "Item/ItemStateOnGround.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsg41.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorShowModel.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/BoomerangBrosNrvAppear.hpp"
#include "Library/Nerve/BoomerangBrosNrvAttack.hpp"
#include "Library/Nerve/BoomerangBrosNrvBlowDown.hpp"
#include "Library/Nerve/BoomerangBrosNrvDead.hpp"
#include "Library/Nerve/BoomerangBrosNrvHipDropDown.hpp"
#include "Library/Nerve/BoomerangBrosNrvJump.hpp"
#include "Library/Nerve/BoomerangBrosNrvPressDown.hpp"
#include "Library/Nerve/BoomerangBrosNrvPressDownBlow.hpp"
#include "Library/Nerve/BoomerangBrosNrvStatueWait.hpp"
#include "Library/Nerve/BoomerangBrosNrvSwitchWait.hpp"
#include "Library/Nerve/BoomerangBrosNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArg3Bool.hpp"
#include "Library/Placement/PlacementArg7Bool.hpp"
#include "Library/Placement/PlacementArg7ByIter.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Rail/BezierRailPartLength.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Stage/StageSwitchInitKill.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "Library/Switch/StageSwitchDeadOn.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "Sequence/CourseSelectStateStartFunction.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersNeedlePlant.hpp"
#include "Types.hpp"

extern s32 data_003BA870;
extern s32 data_003BA874;

bool BoomerangBros::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool v6;
    if (!al::isNerve(this, &sBoomerangBrosNrvBlowDown) && !al::isNerve(this, &sBoomerangBrosNrvPressDown) && !al::isNerve(this, &sBoomerangBrosNrvPressDownBlow) && !al::isNerve(this, &sBoomerangBrosNrvHipDropDown)) {
        if (!rp::tryReceiveMsgPressDown(msg, other, self)) {
            v6 = rp::tryReceiveMsgBlowDown(msg, other, self, mBlowDownState, &sBoomerangBrosNrvBlowDown);
            if (!v6) return v6;
        } else {
            BoomerangBrosStateAttack* attackState = mAttackState;
            if (!attackState->mIsDead) attackState->kill();
            if (!rp::isMsgPlayerHipDropAll(msg)) {
                mPressDownBlowState->setBlowDirFromSensor(other);
                al::setNerve(this, &sBoomerangBrosNrvPressDown);
            } else {
                al::setNerve(this, &sBoomerangBrosNrvHipDropDown);
            }
        }
        return true;
    }
    v6 = false;
    return v6;
}

void BoomerangBros::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (al::isNerve(this, &sBoomerangBrosNrvAttack)) {
        BoomerangBrosStateAttack* attackState = mAttackState;
        attackState->tryCatch(self, other);
    }
    if (al::isSensorPlayer(other)) {
        if (al::isSensorName(self, "Attack") && !al::isNerve(this, &sBoomerangBrosNrvBlowDown) && !al::isNerve(this, &sBoomerangBrosNrvPressDown) && !al::isNerve(this, &sBoomerangBrosNrvPressDownBlow) && !al::isNerve(this, &sBoomerangBrosNrvHipDropDown)) {
            al::sendMsgEnemyAttack(other, self);
            if (!al::isNerve(this, &sBoomerangBrosNrvBlowDown) && !al::isNerve(this, &sBoomerangBrosNrvPressDown) && !al::isNerve(this, &sBoomerangBrosNrvPressDownBlow) && !al::isNerve(this, &sBoomerangBrosNrvHipDropDown)) goto L4C;
        }
        return;
    }
L4C:;
    al::sendMsg41(other, self);
}

void BoomerangBros::initAfterPlacement()
{
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f upDir;
    sead::Vector3f startTrans;
    sead::Vector3f arrow;
    sead::Vector3f vector;
    if (mMtxConnector) {
        al::calcUpDirByQuat(&upDir, this);
        vector.setMul(upDir, -150.0f);
        arrow = vector;
        sead::Vector3f* vector3f = &al::getTrans(this);
        vector3.setMul(upDir, 50.0f);
        vector2 = vector3;
        vector4.setAdd(*vector3f, vector2);
        startTrans = vector4;
        al::attachMtxConnectorToCollision(mMtxConnector, this, startTrans, arrow);
    }
}

// Lets out coins, a timer or the item of its group and turns on the switch for the last one that dies.
void BoomerangBros::die(bool isPressDown)
{
    mBoomerangHolder->killHeldWeapons();
    al::startHitReactionDeath(this);
    EnemyCounter* enemyCounter = mEnemyCounter;
    if (!enemyCounter || !enemyCounter->mIsItemMemberNext) {
        if (!mIsDropTimer) {
            if (!isPressDown) {
                rp::appearCountUpCoinThreeByBlowDown(this, mBlowDownState);
            } else {
                rp::appearCountUpCoinThreeAbove(this);
            }
        } else if (!isPressDown) {
            rp::popCountUpTimer(this);
        }
    } else {
        if (unk9C == 0) goto L31;
        sead::Quatf* quatf = &al::getQuat(this);
        rp::appearItemBoomerangFlowerPopUpAbove(this, al::getTrans(this), *quatf);
        al::startHitReaction(this, "\203\101\203\103\203\145\203\200\217\157\214\273" /* アイテム出現 */);
    }
    if (!mEnemyCounter) goto L36;
L31:;
    if (!rp::isAllOtherMembersDead(mEnemyCounter)) goto L38;
L36:;
    al::onSwitchDeadOn(&((al::IUseStageSwitch&)*this));
L38:;
    al::setNerve(this, &sBoomerangBrosNrvDead);
    kill();
}

void BoomerangBros::init(const al::ActorInitInfo& info)
{
    al::FunctorBase functorBase;
    s32 b30;
    s32 b2c;
    s32 b28;
    s32 b24;
    BrosWeaponHolder* boomerangHolder;
    sead::Vector3f* vector3f2;
    al::initActorWithArchiveName(this, info, "BoomerangBros", NULL);
    sead::Vector3f* vector3f = &al::getTrans(this);
    f32 x5 = vector3f->x;
    f32 y = vector3f->y;
    mConnectedTrans.z = vector3f->z;
    mConnectedTrans.x = x5;
    mConnectedTrans.y = y;
    b30 = -1;
    bool v3 = al::tryGetArg0(&b30, info);
    if (v3 && b30 == 0) {
        mMtxConnector = new al::MtxConnector();
    }
    b2c = -1;
    bool v7 = al::tryGetArg1(&b2c, info);
    if (v7) unk98 = (f32)b2c;
    b28 = -1;
    bool v9 = al::tryGetArg2(&b28, info);
    if (v9) unk9C = b28 == -1 ? 1 : 0;
    s32 isAdjustShadowLength = 0;
    b24 = -1;
    bool v12 = al::tryGetArg3(&b24, info);
    if (v12) isAdjustShadowLength = b24 != -1 ? 1 : 0;
    al::tryGetArg7(&mIsDropTimer, info);
    void* p3 = operator new(8);
    if (p3) {
        void* p4 = p3;
        field<s32>(p4, 0x0) = (s32)al::getActorParamF32(this, "\203\165\201\133\203\201\203\211\203\223[\223\236\222\102\213\227\227\243]" /* ブーメラン[到達距離] */);
        p3 = p4;
        field<s32>(p4, 0x4) = (s32)al::getActorParamF32(this, "\217\157\214\273\215\202\202\263[\203\176\203\130\203\145\203\212\201\133\203\173\203\142\203\116\203\130]" /* 出現高さ[ミステリーボックス] */);
    }
    mParam = (BoomerangBrosParam*)p3;
    BrosWeaponHolder* p5 = new BrosWeaponHolder();
    mBoomerangHolder = p5;
    al::LiveActor* boomerang1 = createBoomerang(info, "\203\165\201\133\203\201\203\211\203\2231\215\206" /* ブーメラン1号 */, p5, *mParam->mBoomerangReach);
    mBoomerangHolder->addWeapon(boomerang1);
    al::LiveActor* boomerang2 = createBoomerang(info, "\203\165\201\133\203\201\203\211\203\2232\215\206" /* ブーメラン2号 */, mBoomerangHolder, *mParam->mBoomerangReach);
    mBoomerangHolder->addWeapon(boomerang2);
    rp::registerPopCoin((al::LiveActor*)mBoomerangHolder, "\203\165\201\133\203\201\203\211\203\223\203\172\203\213\203\137" /* ブーメランホルダ */, info, 3);
    al::initSubActorKeeperNoFile(this, info, mBoomerangHolder->mWeaponNum);
    s32 i = 0;
    for (;;) {
        boomerangHolder = mBoomerangHolder;
        al::LiveActor** weaponNum = (al::LiveActor**)boomerangHolder->mWeaponNum;
        al::LiveActor** p6 = weaponNum;
        s32 index = i;
        if ((s32)p6 <= index) break;
        if ((u32)(s32)p6 > (u32)index) weaponNum = boomerangHolder->mWeapons;
        al::registerSubActorSyncClipping(this, (u32)(s32)p6 > (u32)index ? weaponNum[i] : NULL);
        i++;
    }
    f32 sensorRadius = al::getSensorRadius(boomerangHolder->mWeaponNum != 0 ? *boomerangHolder->mWeapons : NULL, "Body");
    al::setClippingInfo(this, NULL, sensorRadius + *mParam->mBoomerangReach);
    al::initNerve(this, &sBoomerangBrosNrvWait, 0xA);
    mAttackState = new BoomerangBrosStateAttack(this, mBoomerangHolder);
    void* p8 = operator new(0x30);
    void* p9 = p8;
    if (p9) {
        BrosWeaponHolder* boomerangHolder2 = mBoomerangHolder;
        al::LiveActor* weapon1 = boomerangHolder2->mWeaponNum != 0 ? *boomerangHolder2->mWeapons : NULL;
        s32 mtxConnector = (s32)mMtxConnector;
        if (mtxConnector != 0) {
            mtxConnector = 1;
            vector3f2 = &mConnectedTrans;
        } else {
            vector3f2 = NULL;
        }
        new (p9) BrosStateAppear(this, info, weapon1, vector3f2, mtxConnector);
        p8 = p9;
    }
    mAppearState = (BrosStateAppear*)p8;
    void* p10 = operator new(0x34);
    void* p11 = p10;
    if (p11) {
        BrosWeaponHolder* boomerangHolder3 = mBoomerangHolder;
        al::LiveActor* weapon2 = boomerangHolder3->mWeaponNum != 0 ? *boomerangHolder3->mWeapons : NULL;
        s32 mtxConnector2 = (s32)mMtxConnector;
        s32 v39 = mtxConnector2;
        if (v39 != 0) mtxConnector2 = 1;
        new (p11) BrosStateMove(this, info, weapon2, v39 != 0 ? &mConnectedTrans : NULL, isAdjustShadowLength, mtxConnector2);
        p10 = p11;
    }
    mMoveState = (BrosStateMove*)p10;
    mBlowDownState = new EnemyStateBlowDown(this, NULL, NULL, false);
    mPressDownBlowState = new EnemyStateBlowDown(this, NULL, "PressDownBlow", false);
    unk7C = (s32)new EnemyStatePressDown(this, NULL, "PressDownPress");
    al::initNerveState(this, mAttackState, &sBoomerangBrosNrvAttack, "[state]\215\125\214\202" /* [state]攻撃 */);
    al::initNerveState(this, mAppearState, &sBoomerangBrosNrvAppear, "[state]\217\157\214\273" /* [state]出現 */);
    al::initNerveState(this, mMoveState, &sBoomerangBrosNrvWait, "[state]\210\332\223\256" /* [state]移動 */);
    al::initNerveState(this, mMoveState, &sBoomerangBrosNrvJump, "[state]\203\166\203\214\203\103\203\204\201\133\202\251\202\347\211\223\202\255\202\326\210\332\223\256" /* [state]プレイヤーから遠くへ移動 */);
    al::initNerveState(this, mBlowDownState, &sBoomerangBrosNrvBlowDown, "[state]\220\201\202\253\224\362\202\321\203\137\203\105\203\223" /* [state]吹き飛びダウン */);
    al::initNerveState(this, (al::NerveStateBase*)unk7C, &sBoomerangBrosNrvHipDropDown, "[state]\203\161\203\142\203\166\203\150\203\215\203\142\203\166\203\137\203\105\203\223" /* [state]ヒップドロップダウン */);
    al::initNerveState(this, mPressDownBlowState, &sBoomerangBrosNrvPressDownBlow, "[state]\223\245\202\334\202\352\203\137\203\105\203\223" /* [state]踏まれダウン */);
    if (!mIsDropTimer) {
        rp::initItemCoin(this, info, 3);
    } else {
        rp::initItemCountUpTimer(this, info);
    }
    if (unk9C != 0 && !mIsDropTimer) rp::initItemBoomerangFlower(this, info);
    bool v63 = al::initStageSwitchA(&((al::IUseStageSwitch&)*this), info);
    if (v63) al::setNerve(this, &sBoomerangBrosNrvSwitchWait);
    bool v67 = al::initStageSwitchKill(&((al::IUseStageSwitch&)*this), info);
    if (v67) {
        s32 v69 = data_003BA874;
        functorBase.mFunction = data_003BA870;
        functorBase.mFunctionAdjustment = v69;
        field<s32>(&functorBase, 0x0) = (s32)data_003D5B6C;
        functorBase.mObject = this;
        al::listenStageSwitchOnKill(&((al::IUseStageSwitch&)*this), functorBase);
    }
    bool v72 = al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info);
    if (v72) {
        al::hideModel(this);
        al::setNerve(this, &sBoomerangBrosNrvAppear);
    }
    if (mMoveState->mIsNoLinkedPoint) {
        unk98 = *mParam->mAppearHeight;
        al::invalidateClipping(this);
        al::hideModel(this);
        al::setNerve(this, &sBoomerangBrosNrvAppear);
    }
    mAppearState->unk28 = unk98;
    al::offCollide(this);
    al::trySyncStageSwitchAppear(this);
    al::trySyncStageSwitchKill(this);
}

void BoomerangBros::kill()
{
    mBoomerangHolder->killHeldWeapons();
    al::LiveActor::kill();
}

void BoomerangBros::appear()
{
    if (!al::isNerve(this, &sBoomerangBrosNrvDead)) {
        al::LiveActor::appear();
        if (al::isNerve(this, &sBoomerangBrosNrvAppear)) mAppearState->mIsInvalidClipping = mFlags.mIsInvalidClipping;
    }
}

void BoomerangBros::control()
{
    if (!mMtxConnector || al::isNerve(this, &sBoomerangBrosNrvBlowDown) || al::isNerve(this, &sBoomerangBrosNrvPressDown) || al::isNerve(this, &sBoomerangBrosNrvPressDownBlow) || al::isNerve(this, &sBoomerangBrosNrvHipDropDown)) return;
    al::setTrans(this, mConnectedTrans);
    al::MtxConnector* mtxConnector = mMtxConnector;
    sead::Vector3f* vector3f = al::getTransPtr(this);
    mtxConnector->multVec_0026F3A8(vector3f, *vector3f);
}

void BoomerangBros::vf60(EnemyCounter* a1)
{
    mEnemyCounter = a1;
}

BoomerangBros::BoomerangBros(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mParam = NULL;
    mAttackState = NULL;
    mMoveState = NULL;
    mBlowDownState = NULL;
    mPressDownBlowState = NULL;
    unk7C = 0;
    mBoomerangHolder = NULL;
    mEnemyCounter = NULL;
    mMtxConnector = NULL;
    mConnectedTrans = *&sead::Vector3f::zero;
    unk98 = 0.0f;
    unk9C = 1;
    mIsDropTimer = false;
    mBoomerangCoinNum = 0;
}

al::LiveActor* BoomerangBros::createBoomerang(const al::ActorInitInfo& info, const char* name, BrosWeaponHolder* holder, f32 reach)
{
    BoomerangBrosBoomerang* p2;
    p2 = new BoomerangBrosBoomerang(this, name, reach);
    field<s32>(p2, 0x6C) = (s32)holder;
    vcall<void>(p2, 0x4, (s32)&info);
    return (al::LiveActor*)p2;
}

bool al::tryGetArg2(s32* arg, const al::ActorInitInfo& info)
{
    s32 b18;
    s32 v3;
    al::ByamlIter* placementInfo = info.mPlacementInfo;
    if (placementInfo->isValid() && placementInfo->tryGetIntByKey(&b18, "Arg2")) {
        s32 v2 = b18;
        if (v2 != -1) {
            v3 = 1;
            *arg = v2;
            return v3;
        }
    }
    v3 = 0;
    return v3;
}

bool al::tryGetArg1(s32* arg, const al::ActorInitInfo& info)
{
    s32 b18;
    s32 v3;
    al::ByamlIter* placementInfo = info.mPlacementInfo;
    if (placementInfo->isValid() && placementInfo->tryGetIntByKey(&b18, "Arg1")) {
        s32 v2 = b18;
        if (v2 != -1) {
            v3 = 1;
            *arg = v2;
            return v3;
        }
    }
    v3 = 0;
    return v3;
}

bool al::tryGetArg0(f32* arg, const al::ActorInitInfo& info)
{
    return al::tryGetArgF32(arg, *info.mPlacementInfo, "Arg0");
}

void BoomerangBros::makeActorDead()
{
    al::LiveActor::makeActorDead();
}

void BoomerangBrosNrvDead::execute(al::NerveKeeper* a1)
{

}

void BoomerangBrosNrvWait::execute(al::NerveKeeper* a1)
{
    BoomerangBros* host = (BoomerangBros*)a1->mHost;
    al::updateNerveStateAndNextNerve(host, &sBoomerangBrosNrvAttack);
    BrosWeaponHolder* boomerangHolder = host->mBoomerangHolder;
    al::LiveActor* liveActor = boomerangHolder->mWeaponNum != 0 ? *boomerangHolder->mWeapons : NULL;
    if (!liveActor->mFlags.mIsDead) return;
    BrosWeaponHolder* boomerangHolder2 = host->mBoomerangHolder;
    al::LiveActor* liveActor2 = boomerangHolder2->mWeaponNum != 0 ? *boomerangHolder2->mWeapons : NULL;
    liveActor2->appear();
}

void BoomerangBrosNrvAppear::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((BoomerangBros*)a1->mHost, &sBoomerangBrosNrvAttack);
}

void BoomerangBrosNrvAttack::execute(al::NerveKeeper* a1)
{
    BoomerangBros* host = (BoomerangBros*)a1->mHost;
    if (!al::updateNerveState(host)) return;
    if (!rp::isPlayerStatueOnGround()) {
        al::setNerve(host, &sBoomerangBrosNrvWait);
        return;
    }
    host->mMoveState->selectFarthestPoint();
    al::setNerve(host, &sBoomerangBrosNrvJump);
}

void BoomerangBrosNrvBlowDown::execute(al::NerveKeeper* a1)
{
    BoomerangBros* host = (BoomerangBros*)a1->mHost;
    if (al::isFirstStep(host)) al::onCollide(host);
    if (!al::updateNerveState(host)) return;
    host->die(false);
}

void BoomerangBrosNrvPressDownBlow::execute(al::NerveKeeper* a1)
{
    BoomerangBros* host = (BoomerangBros*)a1->mHost;
    if (al::isFirstStep(host)) al::onCollide(host);
    if (!al::updateNerveState(host)) return;
    host->die(true);
}

void BoomerangBrosNrvPressDown::execute(al::NerveKeeper* a1)
{
    BoomerangBros* host = (BoomerangBros*)a1->mHost;
    if (al::isFirstStep(host)) {
        host->mBoomerangHolder->killHeldWeapons();
        al::tryStartAction(host, "PressDownPress");
        al::setVelocityZero(host);
    }
    if (host->mIsDropTimer) rp::tryAppearCountUpTimerAtStep7(host);
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sBoomerangBrosNrvPressDownBlow);
}

void BoomerangBrosNrvHipDropDown::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((BoomerangBros*)a1->mHost, &sBoomerangBrosNrvPressDownBlow);
}

void BoomerangBrosNrvJump::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((BoomerangBros*)a1->mHost, &sBoomerangBrosNrvStatueWait);
}
