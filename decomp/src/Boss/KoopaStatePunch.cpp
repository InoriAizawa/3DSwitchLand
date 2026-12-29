#include "Boss/KoopaStatePunch.hpp"

#include "Boss/Koopa.hpp"
#include "Boss/KoopaStateDemoBlowDamage.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/ParabolicPath.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/KoopaStatePunchNrvPunch.hpp"
#include "Library/Nerve/KoopaStatePunchNrvPunchStart.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetFunction.hpp"
#include "Types.hpp"

void KoopaStatePunch::appear()
{
    mIsDead = false;
    al::setNerve((al::LiveActor*)this, &sKoopaStatePunchNrvPunchStart);
}

KoopaStatePunch::KoopaStatePunch(Koopa* koopa)
{
    mKoopa = koopa;
    initNerve(&sKoopaStatePunchNrvPunchStart, 0);
}

void rp::calcKoopaJumpQuat(sead::Quatf* outQuat, Koopa* koopa, f32 rate)
{
    KoopaMovePointKeeper* movePointKeeper = koopa->mMovePointKeeper;
    al::slerpQuat(outQuat, movePointKeeper->mStartQuat, movePointKeeper->mEndQuat, rate);
}

void rp::calcKoopaJumpTrans(sead::Vector3f* outTrans, Koopa* koopa, f32 rate)
{
    KoopaMovePointKeeper* movePointKeeper = koopa->mMovePointKeeper;
    movePointKeeper->mPath->initFromUpVectorAddHeight(movePointKeeper->mStartTrans, movePointKeeper->mEndTrans, sead::Vector3f::ey, 400.0f);
    movePointKeeper->mPath->calcPosition(outTrans, rate);
}

void KoopaStatePunchNrvPunchStart::execute(al::NerveKeeper* a1)
{
    KoopaStatePunch* host = (KoopaStatePunch*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::tryStartAction(host->mKoopa, "PunchStart");
    f32 transRate = al::calcNerveRate((al::IUseNerve*)host, 0x1E);
    Koopa* koopa = host->mKoopa;
    f32 x13 = transRate;
    rp::calcKoopaJumpTrans(al::getTransPtr(koopa), koopa, x13);
    f32 quatRate = al::calcNerveRate((al::IUseNerve*)host, 0x1E);
    Koopa* koopa2 = host->mKoopa;
    f32 x22 = quatRate;
    rp::calcKoopaJumpQuat(al::getQuatPtr(koopa2), koopa2, x22);
    if (!al::isGreaterEqualStep((al::IUseNerve*)host, 0x1E)) return;
    al::tryStartAction(host->mKoopa, "Punch");
    al::setNerve((al::LiveActor*)host, &sKoopaStatePunchNrvPunch);
}

void KoopaStatePunchNrvPunch::execute(al::NerveKeeper* a1)
{
    KoopaStatePunch* host = (KoopaStatePunch*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        host->mKoopa->shootBeam();
        host->mKoopa->onMovePointStageSwitch();
    }
    if (!al::isActionEnd(host->mKoopa)) return;
    host->kill();
}
