#include "Boss/KoopaStateFirePlayerParts.hpp"

#include "Boss/Koopa.hpp"
#include "Boss/KoopaFunction.hpp"
#include "Boss/KoopaStateFirePlayer.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/KoopaStateFirePlayerNrvFire.hpp"
#include "Library/Nerve/KoopaStateFirePlayerNrvStart.hpp"
#include "Library/Nerve/KoopaStateFirePlayerNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"

void KoopaStateFirePlayer::appear()
{
    if (!mIsWaitFirst) {
        al::setNerve((al::LiveActor*)this, &sKoopaStateFirePlayerNrvStart);
    } else {
        al::setNerve((al::LiveActor*)this, &sKoopaStateFirePlayerNrvWait);
    }
    mIsWaitFirst = true;
    mFireCount = 0;
    mIsDead = false;
}

void KoopaStateFirePlayerNrvFire::execute(al::NerveKeeper* a1)
{
    ((KoopaStateFirePlayer*)a1->mHost)->exeFire();
}

KoopaStateFirePlayer::KoopaStateFirePlayer(Koopa* koopa)
{
    mKoopa = koopa;
    mFireCount = 0;
    mIsWaitFirst = false;
    initNerve(&sKoopaStateFirePlayerNrvWait, 0);
}

void KoopaStateFirePlayerNrvStart::execute(al::NerveKeeper* a1)
{
    KoopaStateFirePlayer* host = (KoopaStateFirePlayer*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::tryStartAction(host->mKoopa, "FireStart");
    sead::Vector3f* playerTrans = &rp::getPlayerPos();
    rp::turnToTargetDegree(host->mKoopa, *playerTrans, 0.2f);
    if (!al::isActionEnd(host->mKoopa)) return;
    al::setNerve((al::LiveActor*)host, &sKoopaStateFirePlayerNrvFire);
}

void KoopaStateFirePlayerNrvWait::execute(al::NerveKeeper* a1)
{
    KoopaStateFirePlayer* host = (KoopaStateFirePlayer*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::tryStartAction(host->mKoopa, "Wait");
    if (host->mKoopa->isPlayerInMovePointRange()) {
        host->kill();
        return;
    }
    sead::Vector3f* playerTrans = &rp::getPlayerPos();
    rp::turnToTargetDegree(host->mKoopa, *playerTrans, 0.2f);
    if (!al::isGreaterEqualStep((al::IUseNerve*)host, 0x18)) return;
    al::setNerve((al::LiveActor*)host, &sKoopaStateFirePlayerNrvStart);
}
