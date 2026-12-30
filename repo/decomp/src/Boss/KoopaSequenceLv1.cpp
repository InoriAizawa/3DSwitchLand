#include "Boss/KoopaSequenceLv1.hpp"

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
#include "Library/Nerve/KoopaSequenceLv1NrvDemoBattleEnd.hpp"
#include "Library/Nerve/KoopaSequenceLv1NrvDemoBattleMiddle.hpp"
#include "Library/Nerve/KoopaSequenceLv1NrvDemoBattleStart.hpp"
#include "Library/Nerve/KoopaSequenceLv1NrvFireLong.hpp"
#include "Library/Nerve/KoopaSequenceLv1NrvFireNear.hpp"
#include "Library/Nerve/KoopaSequenceLv1NrvJump.hpp"
#include "Library/Nerve/KoopaSequenceLv1NrvTurn.hpp"
#include "Library/Nerve/KoopaSequenceLv1NrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Switch/StageSwitchIsOn.hpp"
#include "Scene/SceneUtil.hpp"
#include "Sound/BgmStartByName.hpp"
#include "Types.hpp"

bool KoopaSequenceLv1::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    return false;
}

void KoopaSequenceLv1::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (!al::isSensorPlayer(other)) return;
    al::sendMsg42(other, self);
    al::sendMsgEnemyAttack(other, self);
}

void KoopaSequenceLv1::appear()
{
    al::setNerve((al::LiveActor*)this, &sKoopaSequenceLv1NrvWait);
    KoopaSequence::appear();
}

void KoopaSequenceLv1::control()
{
    bool isLookAtPlayer;
    if (!al::isNerve((al::LiveActor*)this, &sKoopaSequenceLv1NrvFireNear)) {
        isLookAtPlayer = al::isNerve((al::LiveActor*)this, &sKoopaSequenceLv1NrvJump);
        if (!isLookAtPlayer) goto LD;
    }
    isLookAtPlayer = mKoopa->canLookAtPlayer();
LD:;
    mKoopa->setLookAtPlayer(isLookAtPlayer);
    if (mKoopa->isSwitchPressed() && (al::isNerve((al::LiveActor*)this, &sKoopaSequenceLv1NrvFireNear) || al::isNerve((al::LiveActor*)this, &sKoopaSequenceLv1NrvFireLong) || al::isNerve((al::LiveActor*)this, &sKoopaSequenceLv1NrvTurn))) {
        mIsUseBattleCamera = false;
        mKoopa->killFires();
        mKoopa->endBattleCamera();
        rp::stopBgm(3);
        al::setNerve((al::LiveActor*)this, &sKoopaSequenceLv1NrvDemoBattleEnd);
    }
    if (!mIsUseBattleCamera) return;
    mKoopa->updateBattleCamera();
}

KoopaSequenceLv1::KoopaSequenceLv1(Koopa* koopa)
    : KoopaSequence("\203\116\203\142\203\160\210\352\211\361\220\355\226\332\203\126\201\133\203\120\203\223\203\130" /* クッパ一回戦目シーケンス */, koopa)
{
    mIsUseBattleCamera = false;
    initNerve(&sKoopaSequenceLv1NrvWait, 7);
    al::initNerveState((al::IUseNerve*)this, rp::createKoopaStateDemoBattleStart(mKoopa), &sKoopaSequenceLv1NrvDemoBattleStart, "\220\355\223\254\212\112\216\156\203\146\203\202" /* 戦闘開始デモ */);
    al::initNerveState((al::IUseNerve*)this, rp::createKoopaStateDemoBattleMiddle(mKoopa), &sKoopaSequenceLv1NrvDemoBattleMiddle, "\220\355\223\254\222\206\203\146\203\202" /* 戦闘中デモ */);
    al::initNerveState((al::IUseNerve*)this, rp::createKoopaStateDemoBattleEnd(mKoopa), &sKoopaSequenceLv1NrvDemoBattleEnd, "\220\355\223\254\217\111\227\271\203\146\203\202" /* 戦闘終了デモ */);
    al::initNerveState((al::IUseNerve*)this, rp::createKoopaStateFireLong(mKoopa), &sKoopaSequenceLv1NrvFireLong, "\211\212\224\255\216\313(\211\223\213\227\227\243)" /* 炎発射(遠距離) */);
    al::initNerveState((al::IUseNerve*)this, rp::createKoopaStateFireNear(mKoopa), &sKoopaSequenceLv1NrvFireNear, "\211\212\224\255\216\313(\213\337\213\227\227\243)" /* 炎発射(近距離) */);
    al::initNerveState((al::IUseNerve*)this, rp::createKoopaStateJump(mKoopa), &sKoopaSequenceLv1NrvJump, "\203\127\203\203\203\223\203\166" /* ジャンプ */);
    al::initNerveState((al::IUseNerve*)this, rp::createKoopaStateTurnJump(mKoopa), &sKoopaSequenceLv1NrvTurn, "\203\136\201\133\203\223" /* ターン */);
    mKoopa->prepareBattle();
}

void KoopaSequenceLv1NrvJump::execute(al::NerveKeeper* a1)
{
    KoopaSequenceLv1* host = (KoopaSequenceLv1*)a1->mHost;
    if (!al::updateNerveState((al::IUseNerve*)host)) return;
    if (host->mKoopa->isPlayerInBattleArea() && !host->mIsUseBattleCamera) {
        host->mIsUseBattleCamera = true;
        al::setNerve((al::LiveActor*)host, &sKoopaSequenceLv1NrvDemoBattleMiddle);
        return;
    }
    if (!host->mKoopa->isPlayerInArea()) {
        al::setNerve((al::LiveActor*)host, &sKoopaSequenceLv1NrvFireLong);
        return;
    }
    if (host->mKoopa->isPlayerOnSwitchSide()) {
        al::setNerve((al::LiveActor*)host, &sKoopaSequenceLv1NrvJump);
        return;
    }
    if (!host->mKoopa->isPlayerInFront()) {
        al::setNerve((al::LiveActor*)host, &sKoopaSequenceLv1NrvTurn);
        return;
    }
    al::setNerve((al::LiveActor*)host, &sKoopaSequenceLv1NrvFireNear);
}

void KoopaSequenceLv1NrvTurn::execute(al::NerveKeeper* a1)
{
    KoopaSequenceLv1* host = (KoopaSequenceLv1*)a1->mHost;
    if (!al::updateNerveState((al::IUseNerve*)host)) return;
    if (!host->mKoopa->isPlayerInArea()) {
        al::setNerve((al::LiveActor*)host, &sKoopaSequenceLv1NrvFireLong);
        return;
    }
    if (!host->mKoopa->isPlayerInFront()) {
        al::setNerve((al::LiveActor*)host, &sKoopaSequenceLv1NrvJump);
        return;
    }
    al::setNerve((al::LiveActor*)host, &sKoopaSequenceLv1NrvFireNear);
}

void KoopaSequenceLv1NrvWait::execute(al::NerveKeeper* a1)
{
    KoopaSequenceLv1* host = (KoopaSequenceLv1*)a1->mHost;
    al::IUseStageSwitch* koopa = (al::IUseStageSwitch*)(void*)host->mKoopa;
    if (koopa) koopa = (al::IUseStageSwitch*)((u8*)koopa + 0xC);
    if (!al::isOnStageSwitchA(koopa)) return;
    al::setNerve((al::LiveActor*)host, &sKoopaSequenceLv1NrvDemoBattleStart);
}

void KoopaSequenceLv1NrvFireLong::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((al::IUseNerve*)(KoopaSequenceLv1*)a1->mHost, &sKoopaSequenceLv1NrvJump);
}

void KoopaSequenceLv1NrvDemoBattleEnd::execute(al::NerveKeeper* a1)
{
    KoopaSequenceLv1* host = (KoopaSequenceLv1*)a1->mHost;
    if (!al::updateNerveState((al::IUseNerve*)host)) return;
    rp::startBgm("AfterBattle");
    host->kill();
}

void KoopaSequenceLv1NrvFireNear::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((al::IUseNerve*)(KoopaSequenceLv1*)a1->mHost, &sKoopaSequenceLv1NrvJump);
}

void KoopaSequenceLv1NrvDemoBattleMiddle::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((al::IUseNerve*)(KoopaSequenceLv1*)a1->mHost, &sKoopaSequenceLv1NrvFireNear);
}

void KoopaSequenceLv1NrvDemoBattleStart::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((al::IUseNerve*)(KoopaSequenceLv1*)a1->mHost, &sKoopaSequenceLv1NrvFireLong);
}
