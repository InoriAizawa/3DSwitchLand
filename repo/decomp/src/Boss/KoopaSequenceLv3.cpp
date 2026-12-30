#include "Boss/KoopaSequenceLv3Parts.hpp"

#include "Boss/Koopa.hpp"
#include "Boss/KoopaSequence.hpp"
#include "Boss/KoopaSequenceLv3.hpp"
#include "Boss/KoopaStateCreate.hpp"
#include "Boss/KoopaStateHipDrop.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/HitSensor.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/KoopaSequenceLv3NrvDemoBattleEnd.hpp"
#include "Library/Nerve/KoopaSequenceLv3NrvDemoBattleMiddle.hpp"
#include "Library/Nerve/KoopaSequenceLv3NrvDemoBattleStart.hpp"
#include "Library/Nerve/KoopaSequenceLv3NrvFireLong.hpp"
#include "Library/Nerve/KoopaSequenceLv3NrvFireNear.hpp"
#include "Library/Nerve/KoopaSequenceLv3NrvHipDrop.hpp"
#include "Library/Nerve/KoopaSequenceLv3NrvJump.hpp"
#include "Library/Nerve/KoopaSequenceLv3NrvTailAttack.hpp"
#include "Library/Nerve/KoopaSequenceLv3NrvTurn.hpp"
#include "Library/Nerve/KoopaSequenceLv3NrvWait.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Switch/StageSwitchIsOn.hpp"
#include "Scene/SceneUtil.hpp"
#include "Sound/BgmStartByName.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

al::NerveStateBase* rp::createKoopaStateHipDrop(Koopa* koopa)
{
    return (al::NerveStateBase*)new KoopaStateHipDrop(koopa);
}

bool KoopaSequenceLv3::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    return false;
}

void KoopaSequenceLv3::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (!al::isSensorPlayer(other)) return;
    al::sendMsg42(other, self);
    al::sendMsgEnemyAttack(other, self);
}

void KoopaSequenceLv3::decideNextNerve()
{
    if (mKoopa->isPlayerInBattleArea() && !mIsUseBattleCamera) {
        mIsUseBattleCamera = true;
        al::setNerve((al::LiveActor*)this, &sKoopaSequenceLv3NrvDemoBattleMiddle);
        return;
    }
    if (!mKoopa->isPlayerInArea()) {
        al::setNerve((al::LiveActor*)this, &sKoopaSequenceLv3NrvFireLong);
        return;
    }
    if (mKoopa->isPlayerOnSwitchSide()) {
        al::setNerve((al::LiveActor*)this, &sKoopaSequenceLv3NrvHipDrop);
        return;
    }
    if (mKoopa->isPlayerInTailRange()) {
        al::setNerve((al::LiveActor*)this, &sKoopaSequenceLv3NrvTailAttack);
        return;
    }
    if (!mKoopa->isPlayerInFront()) {
        al::setNerve((al::LiveActor*)this, &sKoopaSequenceLv3NrvTurn);
        return;
    }
    al::setNerve((al::LiveActor*)this, &sKoopaSequenceLv3NrvFireNear);
}

void KoopaSequenceLv3::appear()
{
    al::setNerve((al::LiveActor*)this, &sKoopaSequenceLv3NrvWait);
    KoopaSequence::appear();
}

void KoopaSequenceLv3::control()
{
    bool v2;
    if (!al::isNerve((al::LiveActor*)this, &sKoopaSequenceLv3NrvFireNear)) {
        v2 = al::isNerve((al::LiveActor*)this, &sKoopaSequenceLv3NrvJump);
        if (!v2) goto LD;
    }
    v2 = mKoopa->canLookAtPlayer();
LD:;
    mKoopa->setLookAtPlayer(v2);
    if (mKoopa->isSwitchPressed() && (al::isNerve((al::LiveActor*)this, &sKoopaSequenceLv3NrvFireNear) || al::isNerve((al::LiveActor*)this, &sKoopaSequenceLv3NrvFireLong) || al::isNerve((al::LiveActor*)this, &sKoopaSequenceLv3NrvTailAttack) || al::isNerve((al::LiveActor*)this, &sKoopaSequenceLv3NrvTurn))) {
        mIsUseBattleCamera = false;
        mKoopa->killFires();
        mKoopa->endBattleCamera();
        rp::stopBgm(3);
        al::setNerve((al::LiveActor*)this, &sKoopaSequenceLv3NrvDemoBattleEnd);
    }
    if (!mIsUseBattleCamera) return;
    mKoopa->updateBattleCamera();
}

KoopaSequenceLv3::KoopaSequenceLv3(Koopa* koopa)
    : KoopaSequence("\203\116\203\142\203\160\216\117\211\361\220\355\226\332\203\126\201\133\203\120\203\223\203\130" /* クッパ三回戦目シーケンス */, koopa)
{
    mIsUseBattleCamera = false;
    initNerve(&sKoopaSequenceLv3NrvWait, 9);
    al::initNerveState((al::IUseNerve*)this, rp::createKoopaStateDemoBattleStart(mKoopa), &sKoopaSequenceLv3NrvDemoBattleStart, "\220\355\223\254\212\112\216\156\203\146\203\202" /* 戦闘開始デモ */);
    al::initNerveState((al::IUseNerve*)this, rp::createKoopaStateDemoBattleMiddle(mKoopa), &sKoopaSequenceLv3NrvDemoBattleMiddle, "\220\355\223\254\222\206\203\146\203\202" /* 戦闘中デモ */);
    al::initNerveState((al::IUseNerve*)this, rp::createKoopaStateDemoBattleEnd(mKoopa), &sKoopaSequenceLv3NrvDemoBattleEnd, "\220\355\223\254\217\111\227\271\203\146\203\202" /* 戦闘終了デモ */);
    al::initNerveState((al::IUseNerve*)this, rp::createKoopaStateTailAttack(mKoopa), &sKoopaSequenceLv3NrvTailAttack, "\202\265\202\301\202\333\215\125\214\202" /* しっぽ攻撃 */);
    al::initNerveState((al::IUseNerve*)this, rp::createKoopaStateFireLong(mKoopa), &sKoopaSequenceLv3NrvFireLong, "\211\212\224\255\216\313(\211\223\213\227\227\243)" /* 炎発射(遠距離) */);
    al::initNerveState((al::IUseNerve*)this, rp::createKoopaStateFireNear(mKoopa), &sKoopaSequenceLv3NrvFireNear, "\211\212\224\255\216\313(\213\337\213\227\227\243)" /* 炎発射(近距離) */);
    al::initNerveState((al::IUseNerve*)this, rp::createKoopaStateHipDrop(mKoopa), &sKoopaSequenceLv3NrvHipDrop, "\203\161\203\142\203\166\203\150\203\215\203\142\203\166" /* ヒップドロップ */);
    al::initNerveState((al::IUseNerve*)this, rp::createKoopaStateJump(mKoopa), &sKoopaSequenceLv3NrvJump, "\203\127\203\203\203\223\203\166" /* ジャンプ */);
    al::initNerveState((al::IUseNerve*)this, rp::createKoopaStateTurnJump(mKoopa), &sKoopaSequenceLv3NrvTurn, "\203\136\201\133\203\223" /* ターン */);
    mKoopa->prepareBattle();
}

void KoopaSequenceLv3NrvJump::execute(al::NerveKeeper* a1)
{
    KoopaSequenceLv3* host = (KoopaSequenceLv3*)a1->mHost;
    if (!al::updateNerveState((al::IUseNerve*)host)) return;
    host->decideNextNerve();
}

void KoopaSequenceLv3NrvTurn::execute(al::NerveKeeper* a1)
{
    KoopaSequenceLv3* host = (KoopaSequenceLv3*)a1->mHost;
    if (!al::updateNerveState((al::IUseNerve*)host)) return;
    if (!host->mKoopa->isPlayerInArea()) {
        al::setNerve((al::LiveActor*)host, &sKoopaSequenceLv3NrvFireLong);
        return;
    }
    if (!host->mKoopa->isPlayerInFront()) {
        al::setNerve((al::LiveActor*)host, &sKoopaSequenceLv3NrvHipDrop);
        return;
    }
    al::setNerve((al::LiveActor*)host, &sKoopaSequenceLv3NrvFireNear);
}

void KoopaSequenceLv3NrvWait::execute(al::NerveKeeper* a1)
{
    KoopaSequenceLv3* host = (KoopaSequenceLv3*)a1->mHost;
    al::IUseStageSwitch* koopa = (al::IUseStageSwitch*)(void*)host->mKoopa;
    if (koopa) koopa = (al::IUseStageSwitch*)((u8*)koopa + 0xC);
    if (!al::isOnStageSwitchA(koopa)) return;
    al::setNerve((al::LiveActor*)host, &sKoopaSequenceLv3NrvDemoBattleStart);
}

void KoopaSequenceLv3NrvTailAttack::execute(al::NerveKeeper* a1)
{
    KoopaSequenceLv3* host = (KoopaSequenceLv3*)a1->mHost;
    if (!al::updateNerveState((al::IUseNerve*)host)) return;
    if (!host->mKoopa->isPlayerInFront()) {
        al::setNerve((al::LiveActor*)host, &sKoopaSequenceLv3NrvHipDrop);
        return;
    }
    al::setNerve((al::LiveActor*)host, &sKoopaSequenceLv3NrvFireNear);
}

void KoopaSequenceLv3NrvFireLong::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((al::IUseNerve*)(KoopaSequenceLv3*)a1->mHost, &sKoopaSequenceLv3NrvJump);
}

void KoopaSequenceLv3NrvHipDrop::execute(al::NerveKeeper* a1)
{
    KoopaSequenceLv3* host = (KoopaSequenceLv3*)a1->mHost;
    if (!al::updateNerveState((al::IUseNerve*)host)) return;
    host->decideNextNerve();
}

void KoopaSequenceLv3NrvDemoBattleEnd::execute(al::NerveKeeper* a1)
{
    KoopaSequenceLv3* host = (KoopaSequenceLv3*)a1->mHost;
    if (!al::updateNerveState((al::IUseNerve*)host)) return;
    rp::startBgm("AfterBattle");
    host->kill();
}

void KoopaSequenceLv3NrvFireNear::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((al::IUseNerve*)(KoopaSequenceLv3*)a1->mHost, &sKoopaSequenceLv3NrvHipDrop);
}

void KoopaSequenceLv3NrvDemoBattleMiddle::execute(al::NerveKeeper* a1)
{
    KoopaSequenceLv3* host = (KoopaSequenceLv3*)a1->mHost;
    if (!al::updateNerveState((al::IUseNerve*)host)) return;
    if (!host->mKoopa->isPlayerInTailRange()) {
        al::setNerve((al::LiveActor*)host, &sKoopaSequenceLv3NrvHipDrop);
        return;
    }
    al::setNerve((al::LiveActor*)host, &sKoopaSequenceLv3NrvTailAttack);
}

void KoopaSequenceLv3NrvDemoBattleStart::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((al::IUseNerve*)(KoopaSequenceLv3*)a1->mHost, &sKoopaSequenceLv3NrvJump);
}
