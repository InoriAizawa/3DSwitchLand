#include "Boss/KoopaStateDemoBattleEndParts.hpp"

#include "Boss/Koopa.hpp"
#include "Boss/KoopaFunction.hpp"
#include "Boss/KoopaStateDemoBattleEnd.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/Utsubo.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/KoopaStateDemoBattleEndNrvBreakPillar.hpp"
#include "Library/Nerve/KoopaStateDemoBattleEndNrvDown.hpp"
#include "Library/Nerve/KoopaStateDemoBattleEndNrvDownStart.hpp"
#include "Library/Nerve/KoopaStateDemoBattleEndNrvFlinch.hpp"
#include "Library/Nerve/KoopaStateDemoBattleEndNrvRun.hpp"
#include "Library/Nerve/KoopaStateDemoBattleEndNrvTrueForm.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Player/PuppetControl.hpp"
#include "System/ApplicationQuit.hpp"
#include "Types.hpp"

void KoopaStateDemoBattleEnd::kill()
{
    rp::restartTimeLimit();
    al::IUseStageSwitch* koopa = (al::IUseStageSwitch*)(void*)mKoopa;
    if (koopa) koopa = (al::IUseStageSwitch*)((u8*)koopa + 0xC);
    al::tryOnSwitchDeadOn(koopa);
    mKoopa->endSwitchPress();
    mKoopa->endCameraBattleEnd();
    mIsDead = true;
}

void KoopaStateDemoBattleEnd::appear()
{
    rp::stopTimeLimit();
    al::invalidateHitSensors(mKoopa);
    al::offCollide(mKoopa);
    al::setVelocityZero(mKoopa);
    mKoopa->startCameraBattleEnd();
    if (!mKoopa->selectMovePointAtSwitch()) {
        al::setNerve((al::LiveActor*)this, &sKoopaStateDemoBattleEndNrvFlinch);
    } else {
        al::setNerve((al::LiveActor*)this, &sKoopaStateDemoBattleEndNrvRun);
    }
    mIsDead = false;
}

void KoopaStateDemoBattleEndNrvRun::execute(al::NerveKeeper* a1)
{
    ((KoopaStateDemoBattleEnd*)a1->mHost)->exeRun();
}

void KoopaStateDemoBattleEnd::control()
{

}

void KoopaStateDemoBattleEndNrvTrueForm::execute(al::NerveKeeper* a1)
{
    ((KoopaStateDemoBattleEnd*)a1->mHost)->exeTrueForm();
}

KoopaStateDemoBattleEnd::KoopaStateDemoBattleEnd(Koopa* koopa)
{
    mKoopa = koopa;
    initNerve(&sKoopaStateDemoBattleEndNrvBreakPillar, 0);
}

void KoopaStateDemoBattleEndNrvDown::execute(al::NerveKeeper* a1)
{
    KoopaStateDemoBattleEnd* host = (KoopaStateDemoBattleEnd*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::tryStartAction(host->mKoopa, "Down");
    if (!al::isActionEnd(host->mKoopa)) return;
    al::LiveActor* trueFormModel = host->mKoopa->getTrueFormModel();
    Koopa* koopa = host->mKoopa;
    if (!trueFormModel) {
        al::startHitReactionDeath(koopa);
        host->kill();
        return;
    }
    al::startHitReactionDisappear(koopa);
    al::setNerve((al::LiveActor*)host, &sKoopaStateDemoBattleEndNrvTrueForm);
}

void KoopaStateDemoBattleEndNrvDownStart::execute(al::NerveKeeper* a1)
{
    KoopaStateDemoBattleEnd* host = (KoopaStateDemoBattleEnd*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        host->mKoopa->onStageSwitchBySwitch();
        al::tryStartAction(host->mKoopa, "DownStart");
    }
    if (!al::isGreaterEqualStep((al::IUseNerve*)host, 0x46)) return;
    al::setNerve((al::LiveActor*)host, &sKoopaStateDemoBattleEndNrvDown);
}

void KoopaStateDemoBattleEndNrvBreakPillar::execute(al::NerveKeeper* a1)
{
    KoopaStateDemoBattleEnd* host = (KoopaStateDemoBattleEnd*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) host->mKoopa->breakSwitchPillars();
    Koopa* koopa = host->mKoopa;
    rp::turnToTargetDegree(koopa, koopa->getSwitchTrans(), 10.0f);
    if (!al::isGreaterStep((al::IUseNerve*)host, 0x3C)) return;
    al::setNerve((al::LiveActor*)host, &sKoopaStateDemoBattleEndNrvDownStart);
}

void KoopaStateDemoBattleEndNrvFlinch::execute(al::NerveKeeper* a1)
{
    KoopaStateDemoBattleEnd* host = (KoopaStateDemoBattleEnd*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::tryStartAction(host->mKoopa, "Flinch");
    Koopa* koopa = host->mKoopa;
    rp::turnToTargetDegree(koopa, koopa->getSwitchTrans(), 10.0f);
    if (!host->mKoopa->isSwitchPressEnd()) return;
    al::setNerve((al::LiveActor*)host, &sKoopaStateDemoBattleEndNrvBreakPillar);
}
