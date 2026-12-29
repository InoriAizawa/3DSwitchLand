#include "Boss/KoopaStateEndDemo.hpp"

#include "Boss/Koopa.hpp"
#include "Boss/KoopaCameras.hpp"
#include "Boss/KoopaMovePoint.hpp"
#include "Boss/KoopaMovePointSearch.hpp"
#include "Boss/KoopaParts2.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Camera/CameraShakeParam.hpp"
#include "Camera/CameraShakeType.hpp"
#include "Camera/CameraShaker.hpp"
#include "Demo/DemoStarter.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/CounterTimeLimitKill.hpp"
#include "Library/Camera/CameraTargetPos.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorVelocityScale.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/KoopaStateEndDemoNrvBlowDamage.hpp"
#include "Library/Nerve/KoopaStateEndDemoNrvDash.hpp"
#include "Library/Nerve/KoopaStateEndDemoNrvFlinchBack.hpp"
#include "Library/Nerve/KoopaStateEndDemoNrvSwitchOn.hpp"
#include "Library/Nerve/KoopaStateEndDemoNrvWaitDemoEnd.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "MapObj/KoopaSwitch.hpp"
#include "MapObj/NoteObj.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerFireBall.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void rp::startCameraShakeStrong()
{
    CameraShaker* cameraShaker = rp::getCameraShaker();
    s32 step = cameraShaker->mStep;
    if (step > 0) {
        CameraShakeType type = cameraShaker->mType;
        if (type <= cCameraShakeType_Strong) {
            CameraShakeParam* cameraShakeParam = &sCameraShakeParams[type];
            if ((f32)step < (f32)(cameraShakeParam->mStepNum / cameraShakeParam->mWaveNum)) return;
        }
    }
    cameraShaker->mStep = 0;
    cameraShaker->mType = cCameraShakeType_Strong;
}

void Koopa::updateFallVelocity()
{
    al::addVelocityToGravity(this, 2.2f);
    al::scaleVelocity(this, 0.98f);
}

void Koopa::endCameraEndDemo()
{
    al::CameraTicket* lastDemoCamera = mCameras->mLastDemoCamera;
    if (!lastDemoCamera) return;
    al::endCamera(lastDemoCamera);
}

void Koopa::startCameraEndDemo()
{
    al::CameraTicket* lastDemoCamera = mCameras->mLastDemoCamera;
    if (!lastDemoCamera) return;
    al::startCamera(lastDemoCamera);
}

void Koopa::onSwitchKoopaSwitch()
{
    KoopaSwitch* lastSwitch = mParts->mLastSwitch;
    if (!lastSwitch) return;
    lastSwitch->onStageSwitch();
}

void Koopa::pressKoopaSwitch()
{
    KoopaSwitch* lastSwitch = mParts->mLastSwitch;
    if (!lastSwitch) return;
    lastSwitch->breakPillars();
}

void Koopa::setCameraEndDemoTarget(sead::Vector3f* targetPos)
{
    al::CameraTicket* lastDemoCamera = mCameras->mLastDemoCamera;
    if (!lastDemoCamera) return;
    al::setCameraTargetPos(lastDemoCamera, targetPos);
}

void KoopaStateEndDemo::kill()
{
    rp::killCounterTimeLimit();
    mKoopa->endCameraEndDemo();
    mIsDead = true;
}

void KoopaStateEndDemo::appear()
{
    rp::stopTimeLimit();
    mKoopa->startCameraEndDemo();
    if (!mKoopa->isPlayerOnDashPath()) {
        al::setNerve((al::LiveActor*)this, &sKoopaStateEndDemoNrvFlinchBack);
    } else {
        al::setNerve((al::LiveActor*)this, &sKoopaStateEndDemoNrvDash);
    }
    mIsDead = false;
}

KoopaStateEndDemo::KoopaStateEndDemo(Koopa* koopa, const al::ActorInitInfo& info)
{
    DemoStarter* p2;
    mKoopa = koopa;
    mDemoStarter = NULL;
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mCameraTarget.x = sead::Vector3f::zero.x;
    mCameraTarget.y = y;
    mCameraTarget.z = z;
    p2 = new DemoStarter("DemoKoopaDownStage");
    al::initCreateActorNoPlacementInfo((al::LiveActor*)p2, info);
    mDemoStarter = p2;
    initNerve(&sKoopaStateEndDemoNrvFlinchBack, 0);
}

void KoopaStateEndDemoNrvWaitDemoEnd::execute(al::NerveKeeper* a1)
{
    KoopaStateEndDemo* host = (KoopaStateEndDemo*)a1->mHost;
    if (!host->mDemoStarter->mFlags.mIsDead) return;
    host->kill();
}

void KoopaStateEndDemoNrvBlowDamage::execute(al::NerveKeeper* a1)
{
    KoopaStateEndDemo* host = (KoopaStateEndDemo*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        host->mKoopa->startBlowDamage(30.0f, 60.0f);
        host->mKoopa->setCameraEndDemoTarget(&host->mCameraTarget);
    }
    host->mKoopa->updateFallVelocity();
    if (al::isLessStep((al::IUseNerve*)host, 0x46)) {
        sead::Vector3f* koopaPos = &al::getTrans(host->mKoopa);
        f32 x21 = koopaPos->x;
        f32 y = koopaPos->y;
        host->mCameraTarget.z = koopaPos->z;
        host->mCameraTarget.x = x21;
        host->mCameraTarget.y = y;
    }
    if (!al::isGreaterEqualStep((al::IUseNerve*)host, 0x78)) return;
    DemoStarter* demoStarter = host->mDemoStarter;
    demoStarter->appear();
    al::hideModel(host->mKoopa);
    al::setNerve((al::LiveActor*)host, &sKoopaStateEndDemoNrvWaitDemoEnd);
}

void KoopaStateEndDemoNrvDash::execute(al::NerveKeeper* a1)
{
    sead::Vector3f switchDir;
    KoopaStateEndDemo* host = (KoopaStateEndDemo*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host) && !al::isEqualString(al::getPlayingActionName(host->mKoopa), "Dash")) al::tryStartAction(host->mKoopa, "Dash");
    if (!host->mKoopa->isPlayerOnDashPath()) {
        al::setNerve((al::LiveActor*)host, &sKoopaStateEndDemoNrvFlinchBack);
        return;
    }
    rp::calcDirToLastKoopaSwitch(&switchDir, host->mKoopa);
    rp::turnToDirDegree(host->mKoopa, switchDir, 4.0f);
    al::moveTransLocalAxis(host->mKoopa, 2, 40.0f);
}

void KoopaStateEndDemoNrvSwitchOn::execute(al::NerveKeeper* a1)
{
    KoopaStateEndDemo* host = (KoopaStateEndDemo*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        rp::startCameraShakeStrong();
        host->mKoopa->onSwitchKoopaSwitch();
    }
    if (!al::isGreaterEqualStep((al::IUseNerve*)host, 0x14)) return;
    al::setNerve((al::LiveActor*)host, &sKoopaStateEndDemoNrvBlowDamage);
}

void KoopaStateEndDemoNrvFlinchBack::execute(al::NerveKeeper* a1)
{
    sead::Vector3f switchDir;
    KoopaStateEndDemo* host = (KoopaStateEndDemo*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        host->mKoopa->pressKoopaSwitch();
        al::tryStartAction(host->mKoopa, "FlinchBack");
    }
    rp::calcDirToLastKoopaSwitch(&switchDir, host->mKoopa);
    rp::turnToDirDegree(host->mKoopa, switchDir, 4.0f);
    al::moveTransLocalAxis(host->mKoopa, 2, -3.5f);
    if (!al::isGreaterStep((al::IUseNerve*)host, 0x3C)) return;
    al::setNerve((al::LiveActor*)host, &sKoopaStateEndDemoNrvSwitchOn);
}
