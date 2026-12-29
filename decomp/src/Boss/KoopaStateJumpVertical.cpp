#include "Boss/KoopaStateJumpVertical.hpp"

#include "Boss/Koopa.hpp"
#include "Boss/KoopaFunction.hpp"
#include "Boss/KoopaStatePunch.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/KoopaStateJumpVerticalNrvJump.hpp"
#include "Library/Nerve/KoopaStateJumpVerticalNrvLand.hpp"
#include "Library/Nerve/KoopaStateJumpVerticalNrvStart.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"

void KoopaStateJumpVertical::appear()
{
    mIsDead = false;
    al::setNerve((al::LiveActor*)this, &sKoopaStateJumpVerticalNrvStart);
}

KoopaStateJumpVertical::KoopaStateJumpVertical(Koopa* koopa)
{
    mKoopa = koopa;
    initNerve(&sKoopaStateJumpVerticalNrvStart, 0);
}

void KoopaStateJumpVerticalNrvJump::execute(al::NerveKeeper* a1)
{
    KoopaStateJumpVertical* host = (KoopaStateJumpVertical*)a1->mHost;
    al::isFirstStep((al::IUseNerve*)host);
    sead::Vector3f* playerTrans = &rp::getPlayerPos();
    rp::turnToTargetDegree(host->mKoopa, *playerTrans, 6.0f);
    f32 rate = al::calcNerveRate((al::IUseNerve*)host, 0x1E);
    Koopa* koopa = host->mKoopa;
    f32 x13 = rate;
    rp::calcKoopaJumpTrans(al::getTransPtr(koopa), koopa, x13);
    if (!al::isGreaterEqualStep((al::IUseNerve*)host, 0x1E)) return;
    al::setNerve((al::LiveActor*)host, &sKoopaStateJumpVerticalNrvLand);
}

void KoopaStateJumpVerticalNrvLand::execute(al::NerveKeeper* a1)
{
    KoopaStateJumpVertical* host = (KoopaStateJumpVertical*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        al::tryStartAction(host->mKoopa, "JumpBackLand");
        host->mKoopa->onMovePointStageSwitch();
        al::startHitReaction(host->mKoopa, "\222\205\222\156" /* 着地 */);
    }
    if (!al::isActionEnd(host->mKoopa)) return;
    host->kill();
}

void KoopaStateJumpVerticalNrvStart::execute(al::NerveKeeper* a1)
{
    KoopaStateJumpVertical* host = (KoopaStateJumpVertical*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::tryStartAction(host->mKoopa, "JumpBackNormal");
    if (!al::isGreaterEqualStep((al::IUseNerve*)host, 0xA)) return;
    al::setNerve((al::LiveActor*)host, &sKoopaStateJumpVerticalNrvJump);
}
