#include "Boss/KoopaStateReappear.hpp"

#include "Boss/Koopa.hpp"
#include "Boss/KoopaMovePointInit.hpp"
#include "Boss/KoopaMovePointKind.hpp"
#include "Boss/KoopaMovePointSearch.hpp"
#include "Boss/KoopaMoveTrans.hpp"
#include "Boss/KoopaStateDemoBlowDamage.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Effect/EffectEmitAtPos.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/KoopaStateReappearNrvJump.hpp"
#include "Library/Nerve/KoopaStateReappearNrvLand.hpp"
#include "Library/Nerve/KoopaStateReappearNrvSearch.hpp"
#include "Library/Nerve/KoopaStateReappearNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/MarinePlant.hpp"
#include "Math/Vector.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"

bool Koopa::selectMovePointReappear()
{
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f offset;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f frontDir;
    sead::Vector3f vector;
    KoopaMovePointKeeper* movePointKeeper = mMovePointKeeper;
    s32 pointIndex = movePointKeeper->findPointInRange(rp::getPlayerPos());
    if (pointIndex == -1) {
        if (movePointKeeper->mPointIndex == -1) movePointKeeper->setPoint(0);
    } else {
        movePointKeeper->setPoint(pointIndex);
    }
    KoopaMovePointKeeper* movePointKeeper2 = mMovePointKeeper;
    if (movePointKeeper2->mPointIndex != -1) {
        KoopaMovePoint* currentPoint = movePointKeeper2->getCurrentPoint();
        if (currentPoint->mKind == cKoopaMovePointKind_Reappear) {
            movePointKeeper->mStartQuat = movePointKeeper->mEndQuat;
            movePointKeeper->mStartQuat.w = movePointKeeper->mEndQuat.w;
            al::calcFrontDirByQuat(&frontDir, movePointKeeper->mEndQuat);
            vector2.x = 0.0f;
            vector2.y = 1000.0f;
            vector2.z = 0.0f;
            vector.setMul(frontDir, 1000.0f);
            vector3 = vector;
            vector4.setAdd(vector2, vector3);
            offset = vector4;
            vector5.setSub(movePointKeeper->mEndTrans, offset);
            movePointKeeper->mStartTrans = vector5;
            return true;
        }
    }
    return false;
}

void KoopaStateReappear::appear()
{
    al::setNerve((al::LiveActor*)this, &sKoopaStateReappearNrvSearch);
    al::offCollide(mKoopa);
    al::hideModel(mKoopa);
    al::setScaleAll(mKoopa, 1.0f);
    al::setVelocityZero(mKoopa);
    mIsDead = false;
}

KoopaStateReappear::KoopaStateReappear(Koopa* koopa)
{
    mKoopa = koopa;
    initNerve(&sKoopaStateReappearNrvSearch, 0);
}

void KoopaStateReappearNrvSearch::execute(al::NerveKeeper* a1)
{
    KoopaStateReappear* host = (KoopaStateReappear*)a1->mHost;
    if (!host->mKoopa->selectMovePointReappear()) return;
    al::setNerve((al::LiveActor*)host, &sKoopaStateReappearNrvWait);
}

void KoopaStateReappearNrvJump::execute(al::NerveKeeper* a1)
{
    sead::Vector3f frontDir;
    KoopaStateReappear* host = (KoopaStateReappear*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        al::calcFrontDirByQuat(&frontDir, host->mKoopa->getMoveEndQuat());
        rp::turnToDirDegree(host->mKoopa, frontDir, 180.0f);
        al::tryStartAction(host->mKoopa, "JumpBackNormal");
        al::IUseEffectKeeper* koopa = (al::IUseEffectKeeper*)(void*)host->mKoopa;
        if (koopa) koopa = (al::IUseEffectKeeper*)((u8*)koopa + 0x4);
        al::emitEffect(koopa, "RecoverySmoke", NULL);
        al::setSklAnimFrame(host->mKoopa, 0, 16.0f);
    }
    f32 x25 = al::calcNerveRate((al::IUseNerve*)host, 0x19);
    Koopa* koopa2 = host->mKoopa;
    f32 rate = x25;
    rp::calcKoopaMoveTrans(al::getTransPtr(koopa2), koopa2, rate, 400.0f);
    if (!al::isGreaterEqualStep((al::IUseNerve*)host, 0x19)) return;
    host->mKoopa->onMovePointStageSwitch();
    al::tryStartAction(host->mKoopa, "Land");
    al::setNerve((al::LiveActor*)host, &sKoopaStateReappearNrvLand);
}

void KoopaStateReappearNrvLand::execute(al::NerveKeeper* a1)
{
    KoopaStateReappear* host = (KoopaStateReappear*)a1->mHost;
    al::isFirstStep((al::IUseNerve*)host);
    if (!al::isActionEnd(host->mKoopa)) return;
    al::tryStartAction(host->mKoopa, "Wait");
    host->kill();
}

void KoopaStateReappearNrvWait::execute(al::NerveKeeper* a1)
{
    KoopaStateReappear* host = (KoopaStateReappear*)a1->mHost;
    if (!al::isGreaterEqualStep((al::IUseNerve*)host, 5)) return;
    al::showModel(host->mKoopa);
    al::setNerve((al::LiveActor*)host, &sKoopaStateReappearNrvJump);
}
