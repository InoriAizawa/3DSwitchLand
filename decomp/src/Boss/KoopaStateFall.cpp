#include "Boss/KoopaStateFall.hpp"

#include "Boss/Koopa.hpp"
#include "Boss/KoopaFunction.hpp"
#include "Boss/KoopaStatePunch.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/KoopaStateFallNrvFall.hpp"
#include "Library/Nerve/KoopaStateFallNrvLand.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"
#include "Types.hpp"

void KoopaStateFall::appear()
{
    mIsDead = false;
    mKoopa->selectMovePointInRange();
    al::setNerve((al::LiveActor*)this, &sKoopaStateFallNrvFall);
}

KoopaStateFall::KoopaStateFall(Koopa* koopa)
{
    mKoopa = koopa;
    initNerve(&sKoopaStateFallNrvFall, 0);
}

void KoopaStateFallNrvFall::execute(al::NerveKeeper* a1)
{
    KoopaStateFall* host = (KoopaStateFall*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        al::tryStartAction(host->mKoopa, "FallLast");
        sead::Vector3f* vector3f = &rp::getPlayerPos();
        rp::turnToTargetDegree(host->mKoopa, *vector3f, 180.0f);
    }
    f32 x13 = al::calcNerveRate((al::IUseNerve*)host, 0x2D);
    Koopa* koopa = host->mKoopa;
    f32 x17 = x13;
    rp::calcKoopaJumpTrans(al::getTransPtr(koopa), koopa, x17);
    if (!al::isGreaterEqualStep((al::IUseNerve*)host, 0x2D)) return;
    al::setNerve((al::LiveActor*)host, &sKoopaStateFallNrvLand);
}

void KoopaStateFallNrvLand::execute(al::NerveKeeper* a1)
{
    KoopaStateFall* host = (KoopaStateFall*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        al::tryStartAction(host->mKoopa, "JumpBackLand");
        host->mKoopa->onMovePointStageSwitch();
        al::startHitReaction(host->mKoopa, "\215\305\217\211\202\314\222\205\222\156" /* 最初の着地 */);
    }
    if (!al::isActionEnd(host->mKoopa)) return;
    host->kill();
}
