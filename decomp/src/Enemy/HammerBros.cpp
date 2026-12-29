#include "Enemy/HammerBrosParts.hpp"

#include "Area/SoundEmitAreaParts.hpp"
#include "Boss/BunbunStateBattleExeDown.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/BrosStateAppear.hpp"
#include "Enemy/BrosStateMove.hpp"
#include "Enemy/EnemyBlowDownMsg.hpp"
#include "Enemy/EnemyCounter.hpp"
#include "Enemy/EnemyMsgUtil.hpp"
#include "Enemy/EnemyStateBlowDown.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/EnemyStatePressDown.hpp"
#include "Enemy/HammerBros.hpp"
#include "Enemy/HammerBrosHammer.hpp"
#include "Enemy/HammerBrosParam.hpp"
#include "Enemy/HammerBrosStateAttack.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/Indy.hpp"
#include "Enemy/TeresaParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemAppearCountUpCoinThree.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsg41.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorShowModel.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/HammerBrosNrvAppear.hpp"
#include "Library/Nerve/HammerBrosNrvAttack.hpp"
#include "Library/Nerve/HammerBrosNrvBlowDown.hpp"
#include "Library/Nerve/HammerBrosNrvDead.hpp"
#include "Library/Nerve/HammerBrosNrvHipDropDown.hpp"
#include "Library/Nerve/HammerBrosNrvMove.hpp"
#include "Library/Nerve/HammerBrosNrvMoveFar.hpp"
#include "Library/Nerve/HammerBrosNrvPressDown.hpp"
#include "Library/Nerve/HammerBrosNrvPressDownBlow.hpp"
#include "Library/Nerve/HammerBrosNrvSwitchWait.hpp"
#include "Library/Nerve/HammerBrosNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg3Bool.hpp"
#include "Library/Placement/PlacementArg7Bool.hpp"
#include "Library/Placement/PlacementArg7ByIter.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "Library/Switch/StageSwitchDeadOn.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "Sequence/CourseSelectStateStartFunction.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"

extern u8 data_003CBBE4[];
extern u8 data_003CBC68[];
extern u8 data_003CBC74[];
extern u8 data_003CBC88[];
extern u8 data_003CBC98[];

bool HammerBros::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool isReceived;
    if (!al::isNerve(this, &sHammerBrosNrvBlowDown) && !al::isNerve(this, &sHammerBrosNrvPressDown) && !al::isNerve(this, &sHammerBrosNrvPressDownBlow) && !al::isNerve(this, &sHammerBrosNrvHipDropDown)) {
        if (!rp::tryReceiveMsgPressDown(msg, other, self)) {
            isReceived = rp::tryReceiveMsgBlowDown(msg, other, self, mBlowDownState, &sHammerBrosNrvBlowDown);
            if (!isReceived) return isReceived;
        } else if (!rp::isMsgPlayerHipDropAll(msg)) {
            mPressDownBlowState->setBlowDirFromSensor(other);
            al::setNerve(this, &sHammerBrosNrvPressDown);
        } else {
            al::setNerve(this, &sHammerBrosNrvHipDropDown);
        }
        return true;
    }
    isReceived = false;
    return isReceived;
}

void HammerBros::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (al::isSensorPlayer(other)) {
        if (al::isSensorName(self, "Attack") && !al::isNerve(this, &sHammerBrosNrvBlowDown) && !al::isNerve(this, &sHammerBrosNrvPressDown) && !al::isNerve(this, &sHammerBrosNrvPressDownBlow) && !al::isNerve(this, &sHammerBrosNrvHipDropDown)) {
            al::sendMsgEnemyAttack(other, self);
            if (!al::isNerve(this, &sHammerBrosNrvBlowDown) && !al::isNerve(this, &sHammerBrosNrvPressDown) && !al::isNerve(this, &sHammerBrosNrvPressDownBlow) && !al::isNerve(this, &sHammerBrosNrvHipDropDown)) goto L38;
        }
        return;
    }
L38:;
    al::sendMsg41(other, self);
}

void HammerBros::initAfterPlacement()
{

}

void HammerBros::init(const al::ActorInitInfo& info)
{
    s32 arg1;
    s32 arg3;
    al::initActorWithArchiveName(this, info, "HammerBros", NULL);
    void* param = operator new(8);
    if (param) {
        void* newParam = param;
        field<s32>(newParam, 0x0) = (s32)al::getActorParamF32(this, "\203\156\203\223\203\175\201\133[\223\236\222\102\213\227\227\243]" /* ハンマー[到達距離] */);
        param = newParam;
        field<s32>(newParam, 0x4) = (s32)al::getActorParamF32(this, "\217\157\214\273\215\202\202\263[\203\176\203\130\203\145\203\212\201\133\203\173\203\142\203\116\203\130]" /* 出現高さ[ミステリーボックス] */);
    }
    mParam = (HammerBrosParam*)param;
    BrosWeaponHolder* newHolder = new BrosWeaponHolder();
    mHammerHolder = newHolder;
    HammerBrosHammer* hammer1 = createHammer(info, "\203\156\203\223\203\175\201\1331\215\206" /* ハンマー1号 */, newHolder, *mParam->mHammerReach);
    mHammerHolder->addWeapon(hammer1);
    HammerBrosHammer* hammer2 = createHammer(info, "\203\156\203\223\203\175\201\1332\215\206" /* ハンマー2号 */, mHammerHolder, *mParam->mHammerReach);
    mHammerHolder->addWeapon(hammer2);
    rp::registerPopCoin((al::LiveActor*)mHammerHolder, "\203\156\203\223\203\175\201\133\203\172\203\213\203\137" /* ハンマーホルダ */, info, 3);
    BrosWeaponHolder* hammerHolder = mHammerHolder;
    f32 hammerRadius = al::getSensorRadius(hammerHolder->mWeaponNum != 0 ? *hammerHolder->mWeapons : NULL, "Body");
    al::setClippingInfo(this, NULL, hammerRadius + *mParam->mHammerReach);
    arg1 = -1;
    bool v17 = al::tryGetArg1(&arg1, info);
    if (v17) unk94 = (f32)arg1;
    arg3 = -1;
    s32 v19 = 0;
    bool v20 = al::tryGetArg3(&arg3, info);
    if (v20) v19 = arg3 != -1 ? 1 : 0;
    al::tryGetArg7(&mIsDropTimer, info);
    al::initNerve(this, &sHammerBrosNrvMove, 0xA);
    mAttackState = new HammerBrosStateAttack(this, mHammerHolder);
    void* appearState = operator new(0x30);
    void* p6 = appearState;
    if (p6) {
        BrosWeaponHolder* hammerHolder2 = mHammerHolder;
        s32 v28 = hammerHolder2->mWeaponNum;
        if (v28 != 0) hammerHolder2 = (BrosWeaponHolder*)hammerHolder2->mWeapons;
        new (p6) BrosStateAppear(this, info, v28 != 0 ? (al::LiveActor*)hammerHolder2->mWeaponNum : NULL, NULL, false);
        appearState = p6;
    }
    mAppearState = (BrosStateAppear*)appearState;
    void* moveState = operator new(0x34);
    void* p8 = moveState;
    if (p8) {
        BrosWeaponHolder* hammerHolder3 = mHammerHolder;
        s32 weaponNum2 = hammerHolder3->mWeaponNum;
        if (weaponNum2 != 0) hammerHolder3 = (BrosWeaponHolder*)hammerHolder3->mWeapons;
        new (p8) BrosStateMove(this, info, weaponNum2 != 0 ? (al::LiveActor*)hammerHolder3->mWeaponNum : NULL, NULL, v19, false);
        moveState = p8;
    }
    mMoveState = (BrosStateMove*)moveState;
    mBlowDownState = new EnemyStateBlowDown(this, NULL, NULL, false);
    mPressDownBlowState = new EnemyStateBlowDown(this, NULL, "PressDownBlow", false);
    mHipDropDownState = new EnemyStatePressDown(this, NULL, "PressDownPress");
    al::initNerveState(this, mAttackState, &sHammerBrosNrvAttack, "[state]\215\125\214\202" /* [state]攻撃 */);
    al::initNerveState(this, mAppearState, &sHammerBrosNrvAppear, "[state]\217\157\214\273" /* [state]出現 */);
    al::initNerveState(this, mMoveState, &sHammerBrosNrvMove, "[state]\210\332\223\256" /* [state]移動 */);
    al::initNerveState(this, mMoveState, &sHammerBrosNrvMoveFar, "[state]\203\166\203\214\203\103\203\204\201\133\202\251\202\347\211\223\202\255\202\326\210\332\223\256" /* [state]プレイヤーから遠くへ移動 */);
    al::initNerveState(this, mBlowDownState, &sHammerBrosNrvBlowDown, "[state]\220\201\202\253\224\362\202\321\203\137\203\105\203\223" /* [state]吹き飛びダウン */);
    al::initNerveState(this, mPressDownBlowState, &sHammerBrosNrvPressDownBlow, "[state]\223\245\202\334\202\352\203\137\203\105\203\223" /* [state]踏まれダウン */);
    al::initNerveState(this, mHipDropDownState, &sHammerBrosNrvHipDropDown, "[state]\203\161\203\142\203\166\203\150\203\215\203\142\203\166\203\137\203\105\203\223" /* [state]ヒップドロップダウン */);
    al::offCollide(this);
    if (!mIsDropTimer) {
        rp::initItemCoin(this, info, 3);
    } else {
        rp::initItemCountUpTimer(this, info);
    }
    bool v53 = al::initStageSwitchA(&((al::IUseStageSwitch&)*this), info);
    if (v53) al::setNerve(this, &sHammerBrosNrvSwitchWait);
    bool v57 = al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info);
    if (v57) {
        al::onCollide(this);
        al::hideModel(this);
        al::setNerve(this, &sHammerBrosNrvAppear);
    }
    if (mMoveState->mPoints.mPtrNum <= 1) {
        al::onCollide(this);
        unk94 = *mParam->mAppearHeight;
        al::invalidateClipping(this);
        al::hideModel(this);
        al::setNerve(this, &sHammerBrosNrvAppear);
    }
    mAppearState->unk28 = unk94;
    al::trySyncStageSwitchAppear(this);
    al::trySyncStageSwitchKill(this);
}

void HammerBros::kill()
{
    mHammerHolder->killHeldWeapons();
    al::LiveActor::kill();
}

void HammerBros::appear()
{
    if (!al::isNerve(this, &sHammerBrosNrvDead)) {
        al::LiveActor::appear();
        if (al::isNerve(this, &sHammerBrosNrvAppear)) mAppearState->mIsInvalidClipping = mFlags.mIsInvalidClipping;
    }
}

void HammerBros::setEnemyCounter(EnemyCounter* counter)
{
    mEnemyCounter = counter;
}

HammerBros::HammerBros(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mParam = NULL;
    mAttackState = NULL;
    mAppearState = NULL;
    mMoveState = NULL;
    mBlowDownState = NULL;
    mPressDownBlowState = NULL;
    mHipDropDownState = NULL;
    mHammerHolder = NULL;
    mEnemyCounter = NULL;
    unk88 = *&sead::Vector3f::zero;
    unk94 = 0.0f;
    mIsDropTimer = false;
    mHammerCoinNum = 0;
}

HammerBrosHammer* HammerBros::createHammer(const al::ActorInitInfo& info, const char* name, BrosWeaponHolder* holder, f32 reach)
{
    void* hammer = operator new(0x90);
    if (hammer) {
        new (hammer) al::LiveActor(name);
        field<s32>(hammer, 0x0) = (s32)data_003CBBE4;
        field<s32>(hammer, 0x4) = (s32)data_003CBC68;
        field<s32>(hammer, 0x68) = 0;
        field<s32>(hammer, 0xC) = (s32)data_003CBC88;
        field<s32>(hammer, 0x64) = (s32)this;
        field<s32>(hammer, 0x8) = (s32)data_003CBC74;
        field<s32>(hammer, 0x60) = (s32)data_003CBC98;
        field<s32>(hammer, 0x6C) = 0;
        field<s32>(hammer, 0x70) = (s32)this;
        field<f32>(hammer, 0x74) = reach;
        copy<3>((u8*)hammer + 0x78, (void*)&sead::Vector3f::zero);
        s32 x9 = bits(sead::Vector3f::zero.x);
        s32 y = bits(sead::Vector3f::zero.y);
        field<s32>(hammer, 0x8C) = bits(sead::Vector3f::zero.z);
        field<s32>(hammer, 0x84) = x9;
        field<s32>(hammer, 0x88) = y;
    }
    vcall<void>(hammer, 0x4, (s32)&info);
    field<s32>(hammer, 0x6C) = (s32)holder;
    return (HammerBrosHammer*)hammer;
}

void HammerBrosNrvDead::execute(al::NerveKeeper* a1)
{

}

void HammerBrosNrvMove::execute(al::NerveKeeper* a1)
{
    HammerBros* host = (HammerBros*)a1->mHost;
    al::updateNerveStateAndNextNerve(host, &sHammerBrosNrvAttack);
    BrosWeaponHolder* hammerHolder = host->mHammerHolder;
    al::LiveActor* hammer = hammerHolder->mWeaponNum != 0 ? *hammerHolder->mWeapons : NULL;
    if (!hammer->mFlags.mIsDead) return;
    BrosWeaponHolder* hammerHolder2 = host->mHammerHolder;
    al::LiveActor* deadHammer = hammerHolder2->mWeaponNum != 0 ? *hammerHolder2->mWeapons : NULL;
    deadHammer->appear();
}

void HammerBrosNrvAppear::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((HammerBros*)a1->mHost, &sHammerBrosNrvAttack);
}

void HammerBrosNrvAttack::execute(al::NerveKeeper* a1)
{
    HammerBros* host = (HammerBros*)a1->mHost;
    if (!al::updateNerveState(host)) return;
    if (!rp::isPlayerStatueOnGround()) {
        al::setNerve(host, &sHammerBrosNrvMove);
        return;
    }
    host->mMoveState->selectFarthestPoint();
    al::setNerve(host, &sHammerBrosNrvMoveFar);
}

void HammerBrosNrvBlowDown::execute(al::NerveKeeper* a1)
{
    HammerBros* host = (HammerBros*)a1->mHost;
    if (al::isFirstStep(host)) al::onCollide(host);
    if (!al::updateNerveState(host)) return;
    host->mHammerHolder->killWeapons();
    if (!host->mIsDropTimer) {
        rp::appearCountUpCoinThreeByBlowDown(host, host->mBlowDownState);
    } else {
        rp::popCountUpTimer(host);
    }
    al::startHitReactionDeath(host);
    EnemyCounter* enemyCounter = host->mEnemyCounter;
    if (!enemyCounter || rp::isAllOtherMembersDead(enemyCounter)) al::onSwitchDeadOn(&((al::IUseStageSwitch&)*host));
    al::setNerve(host, &sHammerBrosNrvDead);
    host->kill();
}

void HammerBrosNrvPressDownBlow::execute(al::NerveKeeper* a1)
{
    HammerBros* host = (HammerBros*)a1->mHost;
    if (al::isFirstStep(host)) {
        host->mHammerHolder->killWeapons();
        al::onCollide(host);
    }
    if (!al::updateNerveState(host)) return;
    if (!host->mIsDropTimer) rp::appearCountUpCoinThreeAbove(host);
    al::startHitReactionDeath(host);
    EnemyCounter* enemyCounter = host->mEnemyCounter;
    if (!enemyCounter || rp::isAllOtherMembersDead(enemyCounter)) al::onSwitchDeadOn(&((al::IUseStageSwitch&)*host));
    al::setNerve(host, &sHammerBrosNrvDead);
    host->kill();
}

void HammerBrosNrvPressDown::execute(al::NerveKeeper* a1)
{
    HammerBros* host = (HammerBros*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "PressDownPress");
        al::setVelocityZero(host);
    }
    if (host->mIsDropTimer) rp::tryAppearCountUpTimerAtStep7(host);
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sHammerBrosNrvPressDownBlow);
}

void HammerBrosNrvHipDropDown::execute(al::NerveKeeper* a1)
{
    HammerBros* host = (HammerBros*)a1->mHost;
    if (!al::updateNerveState(host)) return;
    host->mHammerHolder->killWeapons();
    al::setNerve(host, &sHammerBrosNrvPressDownBlow);
}

void HammerBrosNrvMoveFar::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((HammerBros*)a1->mHost, &sHammerBrosNrvWait);
}
