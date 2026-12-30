#include "Boss/KoopaStateJumpSuper.hpp"

#include "Boss/Koopa.hpp"
#include "Boss/KoopaFunction.hpp"
#include "Boss/KoopaMoveTrans.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/LerpValue.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/KoopaStateJumpSuperNrvJump.hpp"
#include "Library/Nerve/KoopaStateJumpSuperNrvLand.hpp"
#include "Library/Nerve/KoopaStateJumpSuperNrvStart.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"
#include "System/StaticInitializersCounterCoinController.hpp"
#include "Types.hpp"

void KoopaStateJumpSuper::appear()
{
    f32 endScale;
    mIsDead = false;
    al::setNerve((al::LiveActor*)this, &sKoopaStateJumpSuperNrvStart);
    sead::Vector3f* scale = &al::getScale(mKoopa);
    mStartScale = scale->y;
    if (mKoopa->isDashPoint()) {
        endScale = 0.8f;
    } else {
        endScale = 0.75f;
    }
    mEndScale = endScale;
}

KoopaStateJumpSuper::KoopaStateJumpSuper(Koopa* koopa)
{
    mKoopa = koopa;
    initNerve(&sKoopaStateJumpSuperNrvStart, 0);
}

f32 al::calcNerveValue(al::IUseNerve* user, s32 startStep, s32 endStep, f32 start, f32 end)
{
    return al::lerpValue(al::calcNerveRate(user, startStep, endStep), start, end);
}

void KoopaStateJumpSuperNrvJump::execute(al::NerveKeeper* a1)
{
    KoopaStateJumpSuper* host = (KoopaStateJumpSuper*)a1->mHost;
    sead::Vector3f* playerTrans = &rp::getPlayerPos();
    rp::turnToTargetDegree(host->mKoopa, *playerTrans, 6.0f);
    f32 rate = al::calcNerveRate((al::IUseNerve*)host, 0x1E);
    Koopa* koopa = host->mKoopa;
    f32 x9 = rate;
    rp::calcKoopaMoveTrans(al::getTransPtr(koopa), koopa, x9, 1200.0f);
    f32 scale = al::calcNerveValue((al::IUseNerve*)host, 0xA, 0x14, host->mStartScale, host->mEndScale);
    al::setScaleAll(host->mKoopa, scale);
    if (!al::isGreaterEqualStep((al::IUseNerve*)host, 0x1E)) return;
    al::tryStartAction(host->mKoopa, "JumpBackLand");
    al::setNerve((al::LiveActor*)host, &sKoopaStateJumpSuperNrvLand);
}

void KoopaStateJumpSuperNrvLand::execute(al::NerveKeeper* a1)
{
    KoopaStateJumpSuper* host = (KoopaStateJumpSuper*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        host->mKoopa->onMovePointStageSwitch();
        al::startHitReaction(host->mKoopa, "\222\205\222\156" /* 着地 */);
    }
    if (!al::isActionEnd(host->mKoopa)) return;
    host->kill();
}

void KoopaStateJumpSuperNrvStart::execute(al::NerveKeeper* a1)
{
    KoopaStateJumpSuper* host = (KoopaStateJumpSuper*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::tryStartAction(host->mKoopa, "JumpBackNormal");
    if (!al::isGreaterEqualStep((al::IUseNerve*)host, 0xA)) return;
    al::setNerve((al::LiveActor*)host, &sKoopaStateJumpSuperNrvJump);
}
