#include "Boss/KoopaStateFireLongParts.hpp"

#include "Boss/Koopa.hpp"
#include "Boss/KoopaFunction.hpp"
#include "Boss/KoopaStateFireLong.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/KoopaStateFireLongNrvFire.hpp"
#include "Library/Nerve/KoopaStateFireLongNrvStart.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"

void KoopaStateFireLong::appear()
{
    al::setNerve((al::LiveActor*)this, &sKoopaStateFireLongNrvStart);
    mIsDead = false;
}

void KoopaStateFireLongNrvFire::execute(al::NerveKeeper* a1)
{
    ((KoopaStateFireLong*)a1->mHost)->exeFire();
}

KoopaStateFireLong::KoopaStateFireLong(Koopa* koopa)
{
    mKoopa = koopa;
    unk14 = 0;
    initNerve(&sKoopaStateFireLongNrvStart, 0);
}

void KoopaStateFireLongNrvStart::execute(al::NerveKeeper* a1)
{
    KoopaStateFireLong* host = (KoopaStateFireLong*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::tryStartAction(host->mKoopa, "FireLongStart");
    sead::Vector3f* playerTrans = &rp::getPlayerPos();
    rp::turnToTargetDegree(host->mKoopa, *playerTrans, 0.2f);
    if (!al::isActionEnd(host->mKoopa)) return;
    al::setNerve((al::LiveActor*)host, &sKoopaStateFireLongNrvFire);
}
