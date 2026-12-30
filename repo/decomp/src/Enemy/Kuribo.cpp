#include "Enemy/KuriboParts.hpp"

#include "Boss/BunbunStateBattleExeDown.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/EnemyAttackUnlessTrampled.hpp"
#include "Enemy/EnemyBlowDownMsg.hpp"
#include "Enemy/EnemyStateBlowDown.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/EnemyStateJumpOut.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/Indy.hpp"
#include "Enemy/Kuribo.hpp"
#include "Enemy/KuriboTowerReflect.hpp"
#include "Enemy/WalkerStateAttack.hpp"
#include "Enemy/WalkerStateChaseTypes.hpp"
#include "Enemy/WalkerStateFall.hpp"
#include "Enemy/WalkerStateFind.hpp"
#include "Enemy/WalkerStateWander.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Item/CoinCollect.hpp"
#include "Item/CoinCollectParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemAppearCoinByBlowDown.hpp"
#include "Item/KickKouraParts.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsg41.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/ActorShowModel.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/KuriboNrvAttack.hpp"
#include "Library/Nerve/KuriboNrvBlowDown.hpp"
#include "Library/Nerve/KuriboNrvChase.hpp"
#include "Library/Nerve/KuriboNrvFall.hpp"
#include "Library/Nerve/KuriboNrvFind.hpp"
#include "Library/Nerve/KuriboNrvJumpOut.hpp"
#include "Library/Nerve/KuriboNrvPressDown.hpp"
#include "Library/Nerve/KuriboNrvWait.hpp"
#include "Library/Nerve/KuriboNrvWander.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/LinksActorInfo.hpp"
#include "Library/Placement/LinksActorInit.hpp"
#include "Library/Placement/PlacementArg7Bool.hpp"
#include "Library/Placement/PlacementArg7ByIter.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/TreeAExeReaction.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersBubble.hpp"
#include "Types.hpp"

extern s32 data_003DAF14;

void rp::initItemCoinCollect(al::LiveActor* actor, const al::ActorInitInfo& info)
{
    const char* actorName = actor->mActorName;
    al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_ItemDirector);
    s32 coinIndex = -1;
    s32 i = 0;
    if (al::calcLinkChildNum(info) > 0) {
        do {
            if (al::isEqualString(al::getLinksActorObjectName(info, i), "CoinCollect") || al::isEqualString(al::getLinksActorObjectName(info, i), "CoinCollectMystery")) coinIndex = i;
            i++;
        } while (al::calcLinkChildNum(info) > i);
        if (coinIndex != -1) {
            CoinCollect* coinCollect_ = new CoinCollect("\203\130\203\136\201\133\203\201\203\137\203\213" /* スターメダル */);
            void* p2 = coinCollect_;
            al::initLinksActor((al::LiveActor*)coinCollect_, info, coinIndex);
            vcall<void>(p2, 0x18);
            s32 coinPool = field<s32>(iSceneObj, 0x44);
            s32 remainingNum = data_003DAF14;
            s32 coinNum = field<s32>(coinPool, 0x0);
            if (coinNum < field<s32>(coinPool, 0x4)) {
                field<s32>(field<s32>(coinPool, 0x8), coinNum * 4) = (s32)p2;
                field<s32>(coinPool, 0x0)++;
            }
            if (field<s32>(coinPool, 0x18) < field<s32>(coinPool, 0x1C)) {
                s32 entry = field<s32>(coinPool, 0x24);
                if (entry != 0) {
                    field<s32>(coinPool, 0x24) = field<s32>(entry, 0x0);
                    field<s32>(entry, 0x8) = remainingNum;
                    field<s32>(entry, 0xC) = (s32)p2;
                    field<s32>(entry, 0x0) = (s32)actor;
                    field<s32>(entry, 0x4) = (s32)actorName;
                }
                s32 entryNum = field<s32>(coinPool, 0x18);
                if (entryNum < field<s32>(coinPool, 0x1C)) {
                    field<s32>(field<s32>(coinPool, 0x20), entryNum * 4) = entry;
                    field<s32>(coinPool, 0x18)++;
                }
            }
        }
    }
}

void al::setVelocityToGravity(al::LiveActor* actor, f32 speed)
{
    al::ActorPoseKeeperBase* poseKeeper = actor->mPoseKeeper;
    sead::Vector3f* velocity = (sead::Vector3f*)vcall<s32>(poseKeeper, 0x20);
    velocity->setMul(al::getGravity(actor), speed);
}

Kuribo::Kuribo(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mAttackState = NULL;
    mChaseState = NULL;
    mFallState = NULL;
    mFindState = NULL;
    mJumpOutState = NULL;
    mWanderState = NULL;
    mBlowDownState = NULL;
    mIsDropTimer = false;
    mIsDropOneUp = false;
    mIsDropCoinCollect = false;
}

bool rp::isExistLinkCoinCollect(const al::ActorInitInfo& info)
{
    s32 i = 0;
    if (al::calcLinkChildNum(info) > 0) {
        while (!al::isEqualString(al::getLinksActorObjectName(info, i), "CoinCollect")) {
            i++;
            if (al::calcLinkChildNum(info) <= i) return false;
        }
        return true;
    }
    return false;
}

bool Kuribo::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    if (!al::isNerve(this, &sKuriboNrvPressDown) && !al::isNerve(this, &sKuriboNrvBlowDown) && al::isSensorEnemy(self)) {
        if (rp::receiveMsgTrampleAndSetNerve(msg, other, self, this, &sKuriboNrvPressDown)) {
            al::invalidateClipping(this);
            return true;
        }
        if (rp::tryReceiveMsgBlowDown(msg, other, self, mBlowDownState, &sKuriboNrvBlowDown) || ((!al::isNerve(this, &sKuriboNrvJumpOut) || !al::isLessEqualStep(this, 5)) && al::tryReceiveMsgPushAndAddVelocity(this, msg, other, self, 1.0f))) return true;
    }
    return false;
}

void Kuribo::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (!al::isSensorPlayer(other) || !al::isSensorEnemyAttack(self)) {
        if (!al::isSensorEnemy(other)) {
            if (al::isSensorMapObj(other)) al::sendMsg41(other, self);
        } else if (!al::isNerve(this, &sKuriboNrvJumpOut)) {
            al::sendMsgPushAndKillVelocityToTarget(this, self, other);
        }
    } else if (!al::isNerve(this, &sKuriboNrvPressDown) && !al::isNerve(this, &sKuriboNrvBlowDown)) {
        al::sendMsg41(other, self);
        if (rp::sendMsgEnemyAttackUnlessTrampled(other, self) && !al::isNerve(this, &sKuriboNrvAttack)) al::setNerve(this, &sKuriboNrvAttack);
    }
}

void Kuribo::init(const al::ActorInitInfo& info)
{
    al::initActorWithArchiveName(this, info, "Kuribo", NULL);
    al::initNerve(this, &sKuriboNrvWait, 7);
    void* attackState = operator new(0x1C);
    void* p2 = attackState;
    if (p2) {
        new (p2) WalkerStateAttack(this, al::getFrontPtr(this), &sKuriboWalkerStateParam, NULL);
        attackState = p2;
    }
    mAttackState = (WalkerStateAttack*)attackState;
    void* wanderState = operator new(32);
    void* p4 = wanderState;
    if (p4) {
        new (p4) WalkerStateWander(this, al::getFrontPtr(this), &sKuriboWalkerStateParam, &sKuriboWalkerStateWanderParam);
        wanderState = p4;
    }
    mWanderState = (WalkerStateWander*)wanderState;
    void* chaseState = operator new(0x24);
    void* p6 = chaseState;
    if (p6) {
        new (p6) WalkerStateChase(this, al::getFrontPtr(this), &sKuriboWalkerStateParam, &sKuriboWalkerStateChaseParam, true);
        chaseState = p6;
    }
    mChaseState = (WalkerStateChase*)chaseState;
    mFallState = new WalkerStateFall(this, &sKuriboWalkerStateParam);
    void* findState = operator new(0x1C);
    void* p9 = findState;
    if (p9) {
        new (p9) WalkerStateFind(this, al::getFrontPtr(this), &sKuriboWalkerStateParam, &sKuriboWalkerStateFindParam);
        findState = p9;
    }
    mFindState = (WalkerStateFind*)findState;
    mJumpOutState = new EnemyStateJumpOut(this, 2.25f);
    mBlowDownState = new EnemyStateBlowDown(this, NULL, NULL, false);
    al::initNerveState(this, mAttackState, &sKuriboNrvAttack, "[state]\215\125\214\202" /* [state]攻撃 */);
    al::initNerveState(this, mWanderState, &sKuriboNrvWander, "[state]\234\160\234\152" /* [state]徘徊 */);
    al::initNerveState(this, mChaseState, &sKuriboNrvChase, "[state]\222\307\202\242\202\251\202\257" /* [state]追いかけ */);
    al::initNerveState(this, mFallState, &sKuriboNrvFall, "[state]\227\216\211\272" /* [state]落下 */);
    al::initNerveState(this, mFindState, &sKuriboNrvFind, "[state]\203\166\203\214\203\103\203\204\201\133\224\255\214\251" /* [state]プレイヤー発見 */);
    al::initNerveState(this, mJumpOutState, &sKuriboNrvJumpOut, "[state]\224\362\202\321\217\157\202\265" /* [state]飛び出し */);
    al::initNerveState(this, mBlowDownState, &sKuriboNrvBlowDown, "[state]\220\201\202\301\224\362\202\321" /* [state]吹っ飛び */);
    al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info);
    if (al::trySyncStageSwitchAppear(this)) al::setNerve(this, &sKuriboNrvFall);
    al::setColliderFilterSpecialPurpose(this, "\210\332\223\256\220\247\214\300" /* 移動制限 */);
    bool isExistCoinCollect = rp::isExistLinkCoinCollect(info);
    mIsDropCoinCollect = isExistCoinCollect;
    if (isExistCoinCollect) {
        rp::initItemCoinCollect(this, info);
        return;
    }
    al::tryGetArg7(&mIsDropTimer, info);
    if (!mIsDropTimer) {
        rp::initItemCoin(this, info, 1);
        return;
    }
    rp::initItemCountUpTimer(this, info);
}

void KuriboNrvFall::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((Kuribo*)a1->mHost, &sKuriboNrvWander);
}

void KuriboNrvChase::execute(al::NerveKeeper* a1)
{
    Kuribo* host = (Kuribo*)a1->mHost;
    if (rp::killByDeathAreaOrFloorCode(host) || !al::updateNerveStateAndNextNerve(host, &sKuriboNrvWander)) return;
    sead::Vector3f* trans = &al::getTrans(host);
    host->mWanderState->setWanderCenter(*trans);
}

void KuriboNrvAttack::execute(al::NerveKeeper* a1)
{
    Kuribo* host = (Kuribo*)a1->mHost;
    if (rp::killByDeathAreaOrFloorCode(host)) return;
    al::updateNerveStateAndNextNerve(host, &sKuriboNrvWander);
}

void KuriboNrvWander::execute(al::NerveKeeper* a1)
{
    Kuribo* host = (Kuribo*)a1->mHost;
    al::updateNerveState(host);
    if (al::isFirstStep(host)) al::tryStartAction(host, "Walk");
    if (!rp::killByDeathAreaOrFloorCode(host)) {
        if (al::isOnGround(host, 0) && !rp::isNearPlayerTrans(host, 2000.0f)) {
            al::setNerve(host, &sKuriboNrvWait);
            return;
        }
        if (rp::isFindPlayer(host, al::getFront(host), &sKuriboWalkerStateParam) && al::isOnGround(host, 0) && !rp::isPlayerStatueOnGround()) al::setNerve(host, &sKuriboNrvFind);
    }
}

void KuriboNrvJumpOut::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((Kuribo*)a1->mHost, &sKuriboNrvWander);
}

void KuriboNrvBlowDown::execute(al::NerveKeeper* a1)
{
    sead::Quatf itemQuat;
    Kuribo* host = (Kuribo*)a1->mHost;
    if (!al::updateNerveState(host)) return;
    bool isDropCoinCollect = host->mIsDropCoinCollect;
    bool isDropTimer = host->mIsDropTimer;
    if (!isDropCoinCollect) {
        if (isDropTimer) goto LD;
        if (!host->mIsDropOneUp) {
            rp::appearCoinByBlowDown(host, host->mBlowDownState);
            goto L3A;
        }
    } else if (isDropTimer) {
        goto LD;
    }
    if (isDropCoinCollect) {
        rp::appearCoinCollectFromEnemy(host);
        al::startHitReaction(host, "\203\122\203\214\203\116\203\147\203\122\203\103\203\223\217\157\214\273" /* コレクトコイン出現 */);
        goto L3A;
    }
    if (!host->mIsDropOneUp) goto L3A;
    al::makeQuatFrontUp(&itemQuat, al::getFront(host), sead::Vector3f::ey);
    rp::appearOneUpPopUp(host, al::getTrans(host), itemQuat);
    al::startHitReaction(host, "\203\101\203\103\203\145\203\200\217\157\214\273" /* アイテム出現 */);
    goto L3A;
LD:;
    rp::popCountUpTimer(host);
L3A:;
    host->kill();
}

void KuriboNrvWait::execute(al::NerveKeeper* a1)
{
    Kuribo* host = (Kuribo*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "Wait");
        al::setVelocityToGravity(host, 2.25f);
    }
    if (rp::killByDeathAreaOrFloorCode(host) || (al::isOnGround(host, 0) && !rp::isNearPlayerTrans(host, 1500.0f))) return;
    al::setNerve(host, &sKuriboNrvWander);
}

void KuriboNrvPressDown::execute(al::NerveKeeper* a1)
{
    sead::Quatf itemQuat;
    Kuribo* host = (Kuribo*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::setVelocityZero(host);
        al::tryStartAction(host, "PressDown");
    }
    if (!host->mIsDropCoinCollect) {
        if (host->mIsDropTimer) goto L1A;
        if (host->mIsDropOneUp) goto L1C;
        rp::tryAppearCountUpCoinAtStep7(host);
    }
    if (!host->mIsDropTimer) goto L1C;
L1A:;
    rp::tryAppearCountUpTimerAtStep7(host);
L1C:;
    if (!al::isActionEnd(host)) return;
    al::validateClipping(host);
    al::startHitReactionDeath(host);
    if (!host->mIsDropCoinCollect) {
        if (host->mIsDropOneUp) {
            al::makeQuatFrontUp(&itemQuat, al::getFront(host), sead::Vector3f::ey);
            rp::appearOneUpPopUp(host, al::getTrans(host), itemQuat);
            al::startHitReaction(host, "\203\101\203\103\203\145\203\200\217\157\214\273" /* アイテム出現 */);
        }
    } else {
        rp::appearCoinCollectFromEnemy(host);
        al::startHitReaction(host, "\203\122\203\214\203\116\203\147\203\122\203\103\203\223\217\157\214\273" /* コレクトコイン出現 */);
    }
    host->kill();
}

void KuriboNrvFind::execute(al::NerveKeeper* a1)
{
    Kuribo* host = (Kuribo*)a1->mHost;
    if (rp::killByDeathAreaOrFloorCode(host)) return;
    al::updateNerveStateAndNextNerve(host, &sKuriboNrvChase);
}
