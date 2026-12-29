#include "Library/Nerve/GyroLauncherNrvAim.hpp"

#include "Enemy/Wanwan.hpp"
#include "Input/GyroInput.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/CommonLayoutHolder.hpp"
#include "Layout/CounterCoin.hpp"
#include "Layout/CounterCoinController.hpp"
#include "Layout/CounterHolder.hpp"
#include "Layout/GameCannonScope.hpp"
#include "Layout/GuideView3DEnable.hpp"
#include "Library/Camera/Camera.hpp"
#include "Library/Camera/CameraTargetPos.hpp"
#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Collision/CollisionPartsInvalidate.hpp"
#include "Library/Layout/SimpleLayoutAppearWait.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/AngleHV.hpp"
#include "Library/Math/ParallelDirection.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Math/QuatRotateX.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/CounterCoinControllerNrvForceHide.hpp"
#include "Library/Nerve/CounterCoinControllerNrvHide.hpp"
#include "Library/Nerve/GyroLauncherNrvFly.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PatapataWingWarperNrvEnd.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Sound/Se.hpp"
#include "Library/Sound/SeHoldByName.hpp"
#include "Library/Sound/SeVolume.hpp"
#include "Library/Sound/SoundVolumeControl.hpp"
#include "MapObj/GyroLauncher.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppet.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/PuppetFunction.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Player/PuppetSilhouetteShow.hpp"
#include "Raw.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersCounterCoinController.hpp"
#include "Types.hpp"

void GyroLauncher::updateAim()
{
    s32 ba0[33];
    sead::Vector3f* vector3f;
    sead::Vector3f* vector3f2;
    sead::Quatf* quatf2;
    mGyroInput->update();
    sead::Quatf* quatf = &al::getQuat(this);
    s32 x9 = bits(quatf->x);
    s32 y = bits(quatf->y);
    s32 z = bits(quatf->z);
    field<s32>(ba0, 0x3C) = bits(quatf->w);
    field<s32>(ba0, 0x30) = x9;
    field<s32>(ba0, 0x34) = y;
    field<s32>(ba0, 0x38) = z;
    GyroInput* gyroInput = mGyroInput;
    s32 x10 = bits(gyroInput->mFrontDir.x);
    s32 y2 = bits(gyroInput->mFrontDir.y);
    field<s32>(ba0, 0x8) = bits(gyroInput->mFrontDir.z);
    field<s32>(ba0, 0x0) = x10;
    field<s32>(ba0, 0x4) = y2;
    al::calcUpDirByQuat((sead::Vector3f*)((s32)ba0 + 0x60), al::getQuat(this));
    al::calcFrontDirByQuat((sead::Vector3f*)((s32)ba0 + 0x48), al::getQuat(this));
    al::normalizeOrDirZ((sead::Vector3f*)ba0);
    mGyroInput->limitDirection((sead::Vector3f*)ba0, -60.0f, 60.0f, 0.0f, 80.0f);
    if (!al::isParallelDirection(*(sead::Vector3f*)ba0, *(sead::Vector3f*)((s32)ba0 + 0x60), 0.01f)) {
        vector3f = (sead::Vector3f*)((s32)ba0 + 0x60);
        vector3f2 = (sead::Vector3f*)ba0;
        quatf2 = (sead::Quatf*)((s32)ba0 + 0x30);
    } else {
        vector3f = (sead::Vector3f*)((s32)ba0 + 0xC);
        vector3f2 = (sead::Vector3f*)ba0;
        f32 x38 = -field<f32>(ba0, 0x48);
        f32 x39 = -field<f32>(ba0, 0x4C);
        field<f32>(ba0, 0x14) = -field<f32>(ba0, 0x50);
        quatf2 = (sead::Quatf*)((s32)ba0 + 0x30);
        field<f32>(ba0, 0xC) = x38;
        field<f32>(ba0, 0x10) = x39;
    }
    al::makeQuatFrontUp(quatf2, *vector3f2, *vector3f);
    multiplyQuat((sead::Quatf*)((s32)ba0 + 0x70), al::getQuatPtr(this), (sead::Quatf*)((s32)ba0 + 0x30));
    copy<4>((void*)((s32)ba0 + 0x30), (void*)((s32)ba0 + 0x70));
    f32 x52 = field<f32>(ba0, 0x0) * mPrevAimDir.x + field<f32>(ba0, 0x4) * mPrevAimDir.y + field<f32>(ba0, 0x8) * mPrevAimDir.z;
    crossProduct((sead::Vector3f*)((s32)ba0 + 0x54), (sead::Vector3f*)ba0, &mPrevAimDir);
    f32 x57 = field<f32>(ba0, 0x54);
    f32 x58 = field<f32>(ba0, 0x58);
    f32 x59 = field<f32>(ba0, 0x5C);
    f32 angle = atan2F(__builtin_sqrtf(x57 * x57 + x58 * x58 + x59 * x59), x52);
    if (angle >= 0.0002f) {
        f32 x64 = angle;
        if (!(angle > 0.0f)) x64 = -x64;
        f32 volume = x64 * 0.45454544f * 50.0f;
        if (volume < 0.0f) {
            volume = 0.0f;
        } else if (volume > 1.4f) {
            volume = 1.4f;
        }
        f32 x66 = volume;
        if (!(angle > 0.0f)) angle = -angle;
        f32 pitch = 0.1f + angle * 0.35714287f * 50.0f;
        if (x66 > 0.2f) {
            al::Se* se = al::holdSeByName(&((al::IUseAudioKeeper&)*this), "SeSyLvGyroLauncherMove", 2);
            al::setSeVolume((al::SoundVolumeControl*)se, x66);
            se->mTempoRatio = pitch;
        }
    }
    mPrevAimDir.x = field<f32>(ba0, 0x0);
    mPrevAimDir.y = field<f32>(ba0, 0x4);
    mPrevAimDir.z = field<f32>(ba0, 0x8);
    al::Camera* camera = mAimCamera->mCamera;
    al::calcFrontDirByQuat(&mLaunchDir, *(sead::Quatf*)((s32)ba0 + 0x30));
    copy<3>((void*)((s32)ba0 + 0x18), (void*)&sead::Vector3f::ey);
    al::calcUpDirByQuat((sead::Vector3f*)((s32)ba0 + 0x18), *(sead::Quatf*)((s32)ba0 + 0x30));
    ((sead::Vector3f*)((s32)ba0 + 8))->setAdd(al::getTrans(this), sGyroLauncherLaunchOffset);
    copy<3>(&camera->mPosition, (void*)((s32)ba0 + 8));
    ((sead::Vector3f*)((s32)ba0 + 0xC))->setMul(mLaunchDir, 1000.0f);
    copy<3>((void*)((s32)ba0 + 0x24), (void*)((s32)ba0 + 0xC));
    ((sead::Vector3f*)((s32)ba0 + 0xC))->setAdd(camera->mPosition, *(sead::Vector3f*)((s32)ba0 + 0x24));
    copy<3>(&camera->mLookAt, (void*)((s32)ba0 + 0xC));
    copy<3>(&camera->mUp, (void*)((s32)ba0 + 0x18));
}

void GyroLauncher::launch()
{
    sead::Vector3f velocity;
    sead::Vector3f startTrans;
    sead::Vector3f vector2;
    sead::Vector3f upDir;
    sead::Vector3f vector;
    sead::Quatf puppetQuat;
    f32 y;
    f32 z;
    sead::Vector3f* vector3f = &al::getGravity(this);
    f32 x5 = -vector3f->y;
    f32 x6 = -vector3f->z;
    upDir.x = -vector3f->x;
    upDir.y = x5;
    upDir.z = x6;
    al::makeQuatFrontUp(&puppetQuat, mLaunchDir, upDir);
    al::rotateQuatXDirDegree(&puppetQuat, puppetQuat, 70.0f);
    rp::showPuppetSilhouette(mPlayerPuppet);
    rp::setPuppetQuat(mPlayerPuppet, puppetQuat);
    vector.setAdd(al::getTrans(this), sGyroLauncherLaunchOffset);
    y = vector.y;
    z = vector.z;
    startTrans.x = vector.x;
    startTrans.y = y;
    startTrans.z = z;
    rp::setPuppetTrans(mPlayerPuppet, startTrans);
    vector2.setMul(mLaunchDir, mLaunchSpeed);
    f32 y2 = vector2.y;
    f32 z2 = vector2.z;
    velocity.x = vector2.x;
    velocity.y = y2;
    velocity.z = z2;
    rp::setPuppetVelocity(mPlayerPuppet, velocity);
    bool isPredicted = isPredictLanding(1, 0x14, 0);
    mIsLandingPredicted = isPredicted;
    if (!isPredicted) {
        rp::startPuppetAction(mPlayerPuppet, sead::SafeString("CannonFly"));
    } else {
        rp::startPuppetAction(mPlayerPuppet, sead::SafeString("CannonFlyLand"));
    }
    al::setNerve(this, &sGyroLauncherNrvFly);
    rp::endCannonScope();
    rp::validateSceneInput();
    rp::enableGuideView3D();
    al::invalidateCollisionParts(this);
    al::SimpleLayoutAppearWait* gyroGuide = mGyroGuide;
    gyroGuide->kill();
    rp::restartCounterTimeLimit();
}

bool CounterHolder::endHideCounterCoin()
{
    if (mIsNoCounterCoin) return false;
    mCounterCoinController->endHide();
    return true;
}

bool rp::endForceShowCounterCoin()
{
    CounterHolder* counterHolder = rp::getCounterHolder();
    if (counterHolder->mIsNoCounterCoin) return false;
    counterHolder->mCounterCoinController->endForceShow();
    return true;
}

void rp::hideCounterCoin()
{
    rp::getCounterHolder()->hideCounterCoin();
}

bool CounterHolder::hideCounterCoin()
{
    if (mIsNoCounterCoin) return false;
    mCounterCoinController->hide();
    return true;
}

void CounterCoinController::endHide()
{
    al::setNerve((al::LiveActor*)this, &sCounterCoinControllerNrvHide);
}

void CounterCoinController::hide()
{
    if (!mCounterCoin->isEnd()) mCounterCoin->end();
    al::setNerve((al::LiveActor*)this, &sCounterCoinControllerNrvForceHide);
}

void rp::endCannonScope()
{
    CommonLayoutHolder* commonLayoutHolder = rp::getCommonLayoutHolder();
    GameCannonScope* cannonScope = commonLayoutHolder->mCannonScope;
    cannonScope->kill();
    rp::getCounterHolder()->endHideCounterCoin();
}

void rp::startCannonScope()
{
    CommonLayoutHolder* commonLayoutHolder = rp::getCommonLayoutHolder();
    GameCannonScope* cannonScope = commonLayoutHolder->mCannonScope;
    cannonScope->appear();
    rp::getCounterHolder()->hideCounterCoin();
}

void GyroLauncherNrvAim::execute(al::NerveKeeper* a1)
{
    GyroLauncher* host = (GyroLauncher*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::hideModel(host);
        rp::startCannonScope();
        al::SimpleLayoutAppearWait* gyroGuide = host->mGyroGuide;
        gyroGuide->appear();
        al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeOjGyroLauncherPrepare");
    }
    host->updateAim();
    if (!al::isPadTriggerAnyABXY(0)) return;
    host->launch();
}
