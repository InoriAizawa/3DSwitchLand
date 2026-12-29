#include "Boss/KoopaSequenceLv2.hpp"

#include "Boss/Koopa.hpp"
#include "Boss/KoopaSequence.hpp"
#include "Boss/KoopaStateCreate.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/HitSensor.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/KoopaSequenceLv2NrvDemoBattleEnd.hpp"
#include "Library/Nerve/KoopaSequenceLv2NrvDemoBattleMiddle.hpp"
#include "Library/Nerve/KoopaSequenceLv2NrvDemoBattleStart.hpp"
#include "Library/Nerve/KoopaSequenceLv2NrvFireLong.hpp"
#include "Library/Nerve/KoopaSequenceLv2NrvFireNear.hpp"
#include "Library/Nerve/KoopaSequenceLv2NrvJump.hpp"
#include "Library/Nerve/KoopaSequenceLv2NrvTailAttack.hpp"
#include "Library/Nerve/KoopaSequenceLv2NrvTurn.hpp"
#include "Library/Nerve/KoopaSequenceLv2NrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Switch/StageSwitchIsOn.hpp"
#include "Scene/SceneUtil.hpp"
#include "Sound/BgmStartByName.hpp"
#include "Types.hpp"

bool KoopaSequenceLv2::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    return false;
}

void KoopaSequenceLv2::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (!al::isSensorPlayer(other)) return;
    al::sendMsg42(other, self);
    al::sendMsgEnemyAttack(other, self);
}

void KoopaSequenceLv2::appear()
{
    al::setNerve((al::LiveActor*)this, &sKoopaSequenceLv2NrvWait);
    KoopaSequence::appear();
}

void KoopaSequenceLv2::control()
{
    bool isLookAtPlayer;
    if (!al::isNerve((al::LiveActor*)this, &sKoopaSequenceLv2NrvFireNear)) {
        isLookAtPlayer = al::isNerve((al::LiveActor*)this, &sKoopaSequenceLv2NrvJump);
        if (!isLookAtPlayer) goto LD;
    }
    isLookAtPlayer = mKoopa->canLookAtPlayer();
LD:;
    mKoopa->setLookAtPlayer(isLookAtPlayer);
    if (mKoopa->isSwitchPressed() && (al::isNerve((al::LiveActor*)this, &sKoopaSequenceLv2NrvFireNear) || al::isNerve((al::LiveActor*)this, &sKoopaSequenceLv2NrvFireLong) || al::isNerve((al::LiveActor*)this, &sKoopaSequenceLv2NrvTailAttack) || al::isNerve((al::LiveActor*)this, &sKoopaSequenceLv2NrvTurn))) {
        mIsUseBattleCamera = false;
        mKoopa->killFires();
        mKoopa->endBattleCamera();
        rp::stopBgm(3);
        al::setNerve((al::LiveActor*)this, &sKoopaSequenceLv2NrvDemoBattleEnd);
    }
    if (!mIsUseBattleCamera) return;
    mKoopa->updateBattleCamera();
}

KoopaSequenceLv2::KoopaSequenceLv2(Koopa* koopa)
    : KoopaSequence("\203\116\203\142\203\160\223\361\211\361\220\355\226\332\203\126\201\133\203\120\203\223\203\130" /* クッパ二回戦目シーケンス */, koopa)
{
    mIsUseBattleCamera = false;
    initNerve(&sKoopaSequenceLv2NrvWait, 8);
    al::initNerveState((al::IUseNerve*)this, rp::createKoopaStateDemoBattleStart(mKoopa), &sKoopaSequenceLv2NrvDemoBattleStart, "\220\355\223\254\212\112\216\156\203\146\203\202" /* 戦闘開始デモ */);
    al::initNerveState((al::IUseNerve*)this, rp::createKoopaStateDemoBattleMiddle(mKoopa), &sKoopaSequenceLv2NrvDemoBattleMiddle, "\220\355\223\254\222\206\203\146\203\202" /* 戦闘中デモ */);
    al::initNerveState((al::IUseNerve*)this, rp::createKoopaStateDemoBattleEnd(mKoopa), &sKoopaSequenceLv2NrvDemoBattleEnd, "\220\355\223\254\217\111\227\271\203\146\203\202" /* 戦闘終了デモ */);
    al::initNerveState((al::IUseNerve*)this, rp::createKoopaStateTailAttack(mKoopa), &sKoopaSequenceLv2NrvTailAttack, "\202\265\202\301\202\333\215\125\214\202" /* しっぽ攻撃 */);
    al::initNerveState((al::IUseNerve*)this, rp::createKoopaStateFireLong(mKoopa), &sKoopaSequenceLv2NrvFireLong, "\211\212\224\255\216\313(\211\223\213\227\227\243)" /* 炎発射(遠距離) */);
    al::initNerveState((al::IUseNerve*)this, rp::createKoopaStateFireNear(mKoopa), &sKoopaSequenceLv2NrvFireNear, "\211\212\224\255\216\313(\213\337\213\227\227\243)" /* 炎発射(近距離) */);
    al::initNerveState((al::IUseNerve*)this, rp::createKoopaStateJump(mKoopa), &sKoopaSequenceLv2NrvJump, "\203\127\203\203\203\223\203\166" /* ジャンプ */);
    al::initNerveState((al::IUseNerve*)this, rp::createKoopaStateTurnJump(mKoopa), &sKoopaSequenceLv2NrvTurn, "\203\136\201\133\203\223" /* ターン */);
    mKoopa->prepareBattle();
}

void KoopaSequenceLv2NrvJump::execute(al::NerveKeeper* a1)
{
    KoopaSequenceLv2* host = (KoopaSequenceLv2*)a1->mHost;
    if (!al::updateNerveState((al::IUseNerve*)host)) return;
    if (host->mKoopa->isPlayerInBattleArea() && !host->mIsUseBattleCamera) {
        host->mIsUseBattleCamera = true;
        al::setNerve((al::LiveActor*)host, &sKoopaSequenceLv2NrvDemoBattleMiddle);
        return;
    }
    if (!host->mKoopa->isPlayerInArea()) {
        al::setNerve((al::LiveActor*)host, &sKoopaSequenceLv2NrvFireLong);
        return;
    }
    if (host->mKoopa->isPlayerOnSwitchSide()) {
        al::setNerve((al::LiveActor*)host, &sKoopaSequenceLv2NrvJump);
        return;
    }
    if (host->mKoopa->isPlayerInTailRange()) {
        al::setNerve((al::LiveActor*)host, &sKoopaSequenceLv2NrvTailAttack);
        return;
    }
    if (!host->mKoopa->isPlayerInFront()) {
        al::setNerve((al::LiveActor*)host, &sKoopaSequenceLv2NrvTurn);
        return;
    }
    al::setNerve((al::LiveActor*)host, &sKoopaSequenceLv2NrvFireNear);
}

void KoopaSequenceLv2NrvTurn::execute(al::NerveKeeper* a1)
{
    KoopaSequenceLv2* host = (KoopaSequenceLv2*)a1->mHost;
    if (!al::updateNerveState((al::IUseNerve*)host)) return;
    if (!host->mKoopa->isPlayerInArea()) {
        al::setNerve((al::LiveActor*)host, &sKoopaSequenceLv2NrvFireLong);
        return;
    }
    if (!host->mKoopa->isPlayerInFront()) {
        al::setNerve((al::LiveActor*)host, &sKoopaSequenceLv2NrvJump);
        return;
    }
    al::setNerve((al::LiveActor*)host, &sKoopaSequenceLv2NrvFireNear);
}

void KoopaSequenceLv2NrvWait::execute(al::NerveKeeper* a1)
{
    KoopaSequenceLv2* host = (KoopaSequenceLv2*)a1->mHost;
    al::IUseStageSwitch* koopa = (al::IUseStageSwitch*)(void*)host->mKoopa;
    if (koopa) koopa = (al::IUseStageSwitch*)((u8*)koopa + 0xC);
    if (!al::isOnStageSwitchA(koopa)) return;
    al::setNerve((al::LiveActor*)host, &sKoopaSequenceLv2NrvDemoBattleStart);
}

void KoopaSequenceLv2NrvTailAttack::execute(al::NerveKeeper* a1)
{
    KoopaSequenceLv2* host = (KoopaSequenceLv2*)a1->mHost;
    if (!al::updateNerveState((al::IUseNerve*)host)) return;
    if (!host->mKoopa->isPlayerInFront()) {
        al::setNerve((al::LiveActor*)host, &sKoopaSequenceLv2NrvJump);
        return;
    }
    al::setNerve((al::LiveActor*)host, &sKoopaSequenceLv2NrvFireNear);
}

void KoopaSequenceLv2NrvFireLong::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((al::IUseNerve*)(KoopaSequenceLv2*)a1->mHost, &sKoopaSequenceLv2NrvJump);
}

void KoopaSequenceLv2NrvDemoBattleEnd::execute(al::NerveKeeper* a1)
{
    KoopaSequenceLv2* host = (KoopaSequenceLv2*)a1->mHost;
    if (!al::updateNerveState((al::IUseNerve*)host)) return;
    rp::startBgm("AfterBattle");
    host->kill();
}

void KoopaSequenceLv2NrvFireNear::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((al::IUseNerve*)(KoopaSequenceLv2*)a1->mHost, &sKoopaSequenceLv2NrvJump);
}

void KoopaSequenceLv2NrvDemoBattleMiddle::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((al::IUseNerve*)(KoopaSequenceLv2*)a1->mHost, &sKoopaSequenceLv2NrvTailAttack);
}

void KoopaSequenceLv2NrvDemoBattleStart::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((al::IUseNerve*)(KoopaSequenceLv2*)a1->mHost, &sKoopaSequenceLv2NrvFireLong);
}
