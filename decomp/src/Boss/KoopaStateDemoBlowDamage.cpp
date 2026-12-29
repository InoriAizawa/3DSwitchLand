#include "Boss/KoopaStateDemoBlowDamage.hpp"

#include "Boss/Koopa.hpp"
#include "Boss/KoopaCameras.hpp"
#include "Boss/KoopaFunction.hpp"
#include "Boss/KoopaMoveTrans.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Camera/CameraTargetPos.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorVelocityScale.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/KoopaStateDemoBlowDamageNrvBlow.hpp"
#include "Library/Nerve/KoopaStateDemoBlowDamageNrvBreakPillar.hpp"
#include "Library/Nerve/KoopaStateDemoBlowDamageNrvEnd.hpp"
#include "Library/Nerve/KoopaStateDemoBlowDamageNrvFlinch.hpp"
#include "Library/Nerve/KoopaStateDemoBlowDamageNrvRun.hpp"
#include "Library/Nerve/KoopaStateDemoBlowDamageNrvSwitchOn.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/NoteObj.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "System/ApplicationQuit.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

void Koopa::updateBlowVelocity()
{
    al::addVelocityToGravity(this, 2.6f);
    al::scaleVelocity(this, 0.98f);
}

void Koopa::setCameraBattleEndTarget(sead::Vector3f* targetPos)
{
    al::CameraTicket* battleEndCamera = mCameras->mBattleEndCamera;
    if (!battleEndCamera) return;
    al::setCameraTargetPos(battleEndCamera, targetPos);
}

void Koopa::invalidateFirstAreaPoints()
{
    KoopaMovePointKeeper* movePointKeeper = mMovePointKeeper;
    movePointKeeper->invalidateAreaPoints(0);
    movePointKeeper->invalidateAreaPoints(1);
}

void KoopaMovePointKeeper::invalidateAreaPoints(s32 areaId)
{
    s32 i = 0;
    s32 v = i;
    for (;;) {
        sead::PtrArrayImpl* points = mPoints;
        s32 pointNum = points->mPtrNum;
        s32 v3 = i;
        if (pointNum <= v3) break;
        void* point = (u32)pointNum > (u32)v3 ? points->mPtrs[i] : NULL;
        i++;
        if (field<s32>(point, 0x60) == areaId) field<u8>(point, 0x70) = v;
    }
}

void KoopaStateDemoBlowDamage::kill()
{
    rp::restartTimeLimit();
    mKoopa->endSwitchPress();
    mKoopa->endCameraBattleEnd();
    mKoopa->invalidateFirstAreaPoints();
    mIsDead = true;
}

void KoopaStateDemoBlowDamage::appear()
{
    rp::stopTimeLimit();
    al::setVelocityZero(mKoopa);
    if (!mKoopa->selectMovePointAtSwitch()) {
        al::setNerve((al::LiveActor*)this, &sKoopaStateDemoBlowDamageNrvFlinch);
    } else {
        al::setNerve((al::LiveActor*)this, &sKoopaStateDemoBlowDamageNrvRun);
    }
    sead::Vector3f* moveEndTrans = &mKoopa->getMoveEndTrans();
    f32 x21 = moveEndTrans->x;
    f32 y = moveEndTrans->y;
    mCameraTarget.z = moveEndTrans->z;
    mCameraTarget.x = x21;
    mCameraTarget.y = y;
    mKoopa->setCameraBattleEndTarget(&mCameraTarget);
    mKoopa->startCameraBattleEnd();
    mIsDead = false;
}

void KoopaStateDemoBlowDamageNrvRun::execute(al::NerveKeeper* a1)
{
    KoopaStateDemoBlowDamage* host = (KoopaStateDemoBlowDamage*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::tryStartAction(host->mKoopa, "Run");
    sead::Vector3f* vector3f = &host->mKoopa->getMoveEndTrans();
    sead::Vector3f* moveStartTrans = &host->mKoopa->getMoveStartTrans();
    f32 x9 = vector3f->x - moveStartTrans->x;
    f32 x10 = vector3f->y - moveStartTrans->y;
    f32 x11 = vector3f->z - moveStartTrans->z;
    s32 runStep = toInt(__builtin_sqrtf(x9 * x9 + x10 * x10 + x11 * x11) * 0.033333335f);
    f32 x12 = al::calcNerveRate((al::IUseNerve*)host, runStep);
    Koopa* koopa = host->mKoopa;
    f32 rate = x12;
    rp::calcKoopaMoveTrans(al::getTransPtr(koopa), koopa, rate, 0.0f);
    Koopa* koopa2 = host->mKoopa;
    rp::turnToTargetDegree(koopa2, koopa2->getSwitchTrans(), 10.0f);
    if (!al::isGreaterEqualStep((al::IUseNerve*)host, runStep)) return;
    al::setNerve((al::LiveActor*)host, &sKoopaStateDemoBlowDamageNrvFlinch);
}

void KoopaStateDemoBlowDamage::control()
{

}

KoopaStateDemoBlowDamage::KoopaStateDemoBlowDamage(Koopa* koopa)
{
    mKoopa = koopa;
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mCameraTarget.x = sead::Vector3f::zero.x;
    mCameraTarget.y = y;
    mCameraTarget.z = z;
    initNerve(&sKoopaStateDemoBlowDamageNrvRun, 0);
}

void KoopaStateDemoBlowDamageNrvBlow::execute(al::NerveKeeper* a1)
{
    KoopaStateDemoBlowDamage* host = (KoopaStateDemoBlowDamage*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) host->mKoopa->startBlowDamage(20.0f, 43.0f);
    host->mKoopa->updateBlowVelocity();
    if (al::isLessStep((al::IUseNerve*)host, 0x46)) {
        sead::Vector3f* vector3f = &al::getTrans(host->mKoopa);
        f32 x17 = vector3f->x;
        f32 y = vector3f->y;
        host->mCameraTarget.z = vector3f->z;
        host->mCameraTarget.x = x17;
        host->mCameraTarget.y = y;
    }
    if (!al::isStep((al::IUseNerve*)host, 0x5A)) return;
    al::setNerve((al::LiveActor*)host, &sKoopaStateDemoBlowDamageNrvEnd);
}

void KoopaStateDemoBlowDamageNrvEnd::execute(al::NerveKeeper* a1)
{
    KoopaStateDemoBlowDamage* host = (KoopaStateDemoBlowDamage*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::setVelocity(host->mKoopa, sead::Vector3f::zero);
    if (!al::isGreaterStep((al::IUseNerve*)host, 0x1E)) return;
    host->kill();
}

void KoopaStateDemoBlowDamageNrvSwitchOn::execute(al::NerveKeeper* a1)
{
    KoopaStateDemoBlowDamage* host = (KoopaStateDemoBlowDamage*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) host->mKoopa->onStageSwitchBySwitch();
    if (!al::isGreaterEqualStep((al::IUseNerve*)host, 0x14)) return;
    al::setNerve((al::LiveActor*)host, &sKoopaStateDemoBlowDamageNrvBlow);
}

void KoopaStateDemoBlowDamageNrvBreakPillar::execute(al::NerveKeeper* a1)
{
    KoopaStateDemoBlowDamage* host = (KoopaStateDemoBlowDamage*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) host->mKoopa->breakSwitchPillars();
    Koopa* koopa = host->mKoopa;
    rp::turnToTargetDegree(koopa, koopa->getSwitchTrans(), 10.0f);
    if (!al::isGreaterEqualStep((al::IUseNerve*)host, 0x3C)) return;
    al::setNerve((al::LiveActor*)host, &sKoopaStateDemoBlowDamageNrvSwitchOn);
}

void KoopaStateDemoBlowDamageNrvFlinch::execute(al::NerveKeeper* a1)
{
    KoopaStateDemoBlowDamage* host = (KoopaStateDemoBlowDamage*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::tryStartAction(host->mKoopa, "Flinch");
    Koopa* koopa = host->mKoopa;
    rp::turnToTargetDegree(koopa, koopa->getSwitchTrans(), 10.0f);
    if (!host->mKoopa->isSwitchPressEnd()) return;
    al::setNerve((al::LiveActor*)host, &sKoopaStateDemoBlowDamageNrvBreakPillar);
}
