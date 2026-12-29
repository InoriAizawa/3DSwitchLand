#include "MapObj/GyroLauncherParts.hpp"

#include "Boss/KoopaCameras.hpp"
#include "Enemy/BombHei.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Input/GyroInput.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemAppearPopUp.hpp"
#include "Layout/ButtonGroupAddButton.hpp"
#include "Layout/CommonLayoutHolder.hpp"
#include "Layout/DokanGuide.hpp"
#include "Layout/GuideView3D.hpp"
#include "Layout/StaffRollLayoutHolder.hpp"
#include "Library/Area/SwitchOnAreaGroupUpdate.hpp"
#include "Library/Camera/AnimCameraInit.hpp"
#include "Library/Camera/Camera.hpp"
#include "Library/Camera/CameraCreate.hpp"
#include "Library/Camera/CameraTargetPos.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/CollisionPartsFilterBase.hpp"
#include "Library/Collision/SphereMoveCheck.hpp"
#include "Library/Collision/SphereMoveHitInfo.hpp"
#include "Library/Collision/TriangleFilterBase.hpp"
#include "Library/Collision/TriangleWallCode.hpp"
#include "Library/Collision/WallTriangleFilter.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/Layout/SimpleLayoutAppearWait.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorHitReactionStart.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/MakeQuat.hpp"
#include "Library/Math/MomentRollBall.hpp"
#include "Library/Math/RotateVec.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/GyroLauncherNrvAim.hpp"
#include "Library/Nerve/GyroLauncherNrvBindStart.hpp"
#include "Library/Nerve/GyroLauncherNrvFly.hpp"
#include "Library/Nerve/GyroLauncherNrvInside.hpp"
#include "Library/Nerve/GyroLauncherNrvLand.hpp"
#include "Library/Nerve/GyroLauncherNrvReady.hpp"
#include "Library/Nerve/GyroLauncherNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PatapataWingWarperNrvEnd.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nn/GyroscopeReaderDirection.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArg7Bool.hpp"
#include "Library/Placement/PlacementArg7ByIter.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Scene/SceneObjHolderGetObj.hpp"
#include "Library/Sead/PerspectiveProjection.hpp"
#include "Library/Sead/ProjectionScreenPos.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Stage/StageSwitchTryOn.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/GyroLauncher.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/KickStone.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerBindPuppet.hpp"
#include "Player/PlayerCollision.hpp"
#include "Player/PlayerGroundFollower.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerPuppet.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/PuppetDamageFloor.hpp"
#include "Player/PuppetFunction.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Player/Triangle.hpp"
#include "Raw.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"
#include "Util/PadHoldUtil.hpp"

void GyroInput::reset(f32 tiltDegree)
{
    sead::Matrix34f tiltMtx;
    sead::Matrix34f baseMtx;
    sead::Quatf tiltQuat;
    nn::math::MTX34Copy(&baseMtx, &sIdentityMatrix34);
    makeQuat(&tiltQuat, &sead::Vector3f::ex, tiltDegree * 0.017453292f);
    makeRotation(&tiltMtx, &tiltQuat);
    copyMatrix(&mBaseMtx, &tiltMtx);
    mReader->EnableAxisRotation();
    mReader->SetAxisRotationMatrix(mBaseMtx);
}

GyroInput* rp::getGyroInput()
{
    al::ISceneObj* iSceneObj = al::tryGetSceneObj(cSceneObjId_GyroInput);
    if (iSceneObj) return (GyroInput*)iSceneObj;
    return (GyroInput*)al::createSceneObj(cSceneObjId_GyroInput);
}

bool GyroLauncher::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    s32 isReceived;
    if (al::isMsg54(msg)) return al::isNerve(this, &sGyroLauncherNrvWait);
    if (al::isMsgPlayerFloorTouch(msg)) {
        isReceived = 1;
        mFloorTouchTimer = 3;
    } else {
        if (rp::isMsgBindStart(msg)) {
            s32 floorTouchTimer = mFloorTouchTimer;
            mBindTimer = 3;
            if (floorTouchTimer > 0 && rp::isPadHoldSquat(0)) goto L51;
        }
        if (!rp::isMsgBindInit(msg)) {
            if (!rp::isMsgBindCancel(msg)) {
                if (al::isMsg59(msg)) {
                    PlayerBindPuppet* playerPuppet = mPlayerPuppet;
                    if (playerPuppet) {
                        rp::sendPuppetMsg59(playerPuppet);
                        goto L4F;
                    }
                }
                return false;
            }
        L4F:;
            endBind();
        } else {
            mPlayerPuppet = rp::startPlayerPuppet(self, other);
            al::invalidateClipping(this);
            rp::invalidateStageOperation();
            rp::stopTimeLimitCounter();
            mGyroInput->setMagnification(2.5f);
            mGyroInput->mStickSpeed = 2.5f;
            mGyroInput->mZeroDriftMode = 1;
            mGyroInput->reset(-10.0f);
            mGyroInput->reset();
            al::setNerve(this, &sGyroLauncherNrvBindStart);
        }
    L51:;
        isReceived = 1;
    }
    return isReceived;
}

void GyroLauncher::endByWallHit()
{
    sead::Vector3f velocity = rp::getPuppetVelocity(mPlayerPuppet);

    const sead::Vector3f& gravity = al::getGravity(this);
    sead::Vector3f up = { -gravity.x, -gravity.y, -gravity.z };
    sead::Quatf quat;
    al::makeQuatUpFront(&quat, up, mLaunchDir);
    rp::setPuppetQuat(mPlayerPuppet, quat);
    rp::startPuppetAction(mPlayerPuppet, "RollingHit");

    sead::Vector3f hitNormal;
    if (rp::isPuppetTouchCeiling(mPlayerPuppet)) {
        rp::getPuppetCeilingNormal(&hitNormal, mPlayerPuppet);
    } else if (rp::isPuppetTouchWall(mPlayerPuppet)) {
        rp::getPuppetWallNormal(&hitNormal, mPlayerPuppet);
    }
    al::reboundVecRestrict(&velocity, hitNormal, 1.0f, 0.0f);

    f32 speed = __builtin_sqrtf(velocity.x * velocity.x + velocity.y * velocity.y + velocity.z * velocity.z);
    if (speed > 0.0f) {
        f32 rate = 1.0f / speed;
        velocity.x *= rate;
        velocity.y *= rate;
        velocity.z *= rate;
    }
    velocity.y = 20.0f;
    rp::setPuppetVelocity(mPlayerPuppet, velocity);
    rp::startPuppetUpperPunchTimer(mPlayerPuppet, 15);
    rp::endPuppetAndNull(&mPlayerPuppet, NULL);

    al::endCamera(mAimCamera);
    if (mOverheadCamera) al::endCamera(mOverheadCamera);
    if (mFlags.mIsHideModel) al::showModel(this);
    al::validateClipping(this);
    al::validateCollisionParts(this);
    al::startHitReaction(this, "\225\307\203\161\203\142\203\147" /* 壁ヒット */);
    al::setNerve(this, &sGyroLauncherNrvWait);
}

void GyroLauncher::attackSensor(al::HitSensor* self, al::HitSensor* other)
{

}

void GyroLauncher::exeFly()
{
    sead::Vector3f vector;
    sead::Quatf puppetQuat;
    PlayerCollisionHit playerCollisionHit;
    if (al::isFirstStep(this)) {
        rp::showPuppetModel(mPlayerPuppet);
        al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeOjGyroLauncherFire");
        rp::startPuppetSe(mPlayerPuppet, "SePvJumpObj");
        rp::enablePuppetWearBox(mPlayerPuppet);
    }
    updateFly();
    if (al::isStep(this, 0xA)) al::showModel(this);
    if (!al::isGreaterStep(this, 4) || !rp::isPuppetTouchAny(mPlayerPuppet)) {
        if (!al::isGreaterStep(this, 0x258)) {
            if (!al::isInDeathArea(rp::getPuppetTrans(mPlayerPuppet))) {
                updateFlyCamera();
                return;
            }
            rp::startPuppetAction(mPlayerPuppet, sead::SafeString("CannonFly"));
            rp::startPuppetUpperPunchTimer(mPlayerPuppet, 0xF);
            rp::endPuppetAndNull(&mPlayerPuppet, NULL);
            al::endCamera(mAimCamera);
            al::CameraTicket* overheadCamera = mOverheadCamera;
            if (overheadCamera) al::endCamera(overheadCamera);
            if (!mFlags.mIsHideModel) goto LCC;
        } else {
            rp::startPuppetAction(mPlayerPuppet, sead::SafeString("CannonFly"));
            rp::startPuppetUpperPunchTimer(mPlayerPuppet, 0xF);
            rp::endPuppetAndNull(&mPlayerPuppet, NULL);
            al::endCamera(mAimCamera);
            al::CameraTicket* overheadCamera2 = mOverheadCamera;
            if (overheadCamera2) al::endCamera(overheadCamera2);
            if (!mFlags.mIsHideModel) goto LCC;
        }
        al::showModel(this);
    LCC:;
        al::validateClipping(this);
        al::validateCollisionParts(this);
        al::setNerve(this, &sGyroLauncherNrvWait);
        return;
    }
    if (rp::isPuppetTouchWall(mPlayerPuppet) || !rp::isPuppetOnGround(mPlayerPuppet)) {
        endByWallHit();
        return;
    }
    playerCollisionHit.mNormal.x = 0.0f;
    playerCollisionHit.mNormal.y = 0.0f;
    playerCollisionHit.mNormal.z = 0.0f;
    playerCollisionHit.mFloorCode = 0;
    playerCollisionHit.mWallCode = 0;
    playerCollisionHit.mSoundCode = 0;
    playerCollisionHit.mCollisionParts = NULL;
    PlayerBindPuppet* playerPuppet = mPlayerPuppet;
    PlayerCollision* collision = playerPuppet->getCollision();
    collision->getGroundHit(&playerCollisionHit);
    al::CollisionParts* collisionParts = playerCollisionHit.mCollisionParts;
    if (collisionParts) {
        al::HitSensor* connectedSensor = collisionParts->mConnectedSensor;
        if (connectedSensor && al::isSensorHostName(connectedSensor, "BlockNoteWide")) {
            endBind();
            return;
        }
    }
    sead::Vector3f* vector3f = &al::getGravity(this);
    f32 x129 = -vector3f->y;
    f32 x130 = -vector3f->z;
    vector.x = -vector3f->x;
    vector.y = x129;
    vector.z = x130;
    al::makeQuatUpFront(&puppetQuat, vector, mLaunchDir);
    rp::setPuppetQuat(mPlayerPuppet, puppetQuat);
    rp::startPuppetAction(mPlayerPuppet, sead::SafeString("LandStiffen"));
    rp::setPuppetVelocity(mPlayerPuppet, sead::Vector3f::zero);
    al::endCamera(mAimCamera);
    al::CameraTicket* overheadCamera3 = mOverheadCamera;
    if (overheadCamera3) al::endCamera(overheadCamera3);
    if (mFlags.mIsHideModel) al::showModel(this);
    rp::movePuppetOnGround(mPlayerPuppet);
    al::startHitReaction(this, "\222\205\222\156" /* 着地 */);
    al::setNerve(this, &sGyroLauncherNrvLand);
}

void GyroLauncher::updateFlyCamera()
{
    s32 b98[31];
    f32 z;
    al::Camera* camera = mAimCamera->mCamera;
    sead::Vector3f* vector3f = &rp::getPuppetTrans(mPlayerPuppet);
    s32 x5 = bits(vector3f->x);
    s32 y = bits(vector3f->y);
    field<s32>(b98, 0x6C) = bits(vector3f->z);
    field<s32>(b98, 0x64) = x5;
    field<s32>(b98, 0x68) = y;
    PlayerBindPuppet* playerPuppet = mPlayerPuppet;
    if (!mIsLandingPredicted) {
        sead::Vector3f* vector3f2 = &rp::getPuppetUp(playerPuppet);
        field<s32>(b98, 0x40) = bits(vector3f2->x);
        field<s32>(b98, 0x44) = bits(vector3f2->y);
        field<s32>(b98, 0x48) = bits(vector3f2->z);
        sead::Vector3f* vector3f3 = &rp::getPuppetFront(mPlayerPuppet);
        f32 x14 = -vector3f3->z;
        f32 x15 = -vector3f3->y;
        field<f32>(b98, 0x30) = -vector3f3->x;
        field<f32>(b98, 0x34) = x15;
        field<f32>(b98, 0x38) = x14;
    } else {
        sead::Vector3f* vector3f4 = &rp::getPuppetUp(playerPuppet);
        f32 x20 = -vector3f4->z;
        f32 x21 = -vector3f4->y;
        field<f32>(b98, 0x40) = -vector3f4->x;
        field<f32>(b98, 0x44) = x21;
        field<f32>(b98, 0x48) = x20;
        sead::Vector3f* vector3f5 = &rp::getPuppetFront(mPlayerPuppet);
        field<s32>(b98, 0x30) = bits(vector3f5->x);
        field<s32>(b98, 0x34) = bits(vector3f5->y);
        field<s32>(b98, 0x38) = bits(vector3f5->z);
    }
    al::makeQuatRotationRate((sead::Quatf*)((s32)b98 + 0x50), mLaunchDir, *(sead::Vector3f*)((s32)b98 + 64), 0.1f);
    f32 x30 = field<f32>(b98, 0x5C);
    f32 x31 = mLaunchDir.x;
    f32 y2 = mLaunchDir.y;
    z = mLaunchDir.z;
    f32 x32 = field<f32>(b98, 0x50);
    f32 x33 = field<f32>(b98, 0x54);
    f32 x34 = field<f32>(b98, 0x58);
    mLaunchDir.x = x30 * x31 + x33 * z - x34 * y2;
    mLaunchDir.y = x30 * y2 - x32 * z + x34 * x31;
    mLaunchDir.z = x30 * z + x32 * y2 - x33 * x31;
    sead::Vector3f* vector3f6 = &al::getGravity(this);
    f32 downRate = field<f32>(b98, 0x40) * vector3f6->x + field<f32>(b98, 0x44) * vector3f6->y + field<f32>(b98, 0x48) * vector3f6->z;
    if (mOverheadCamera && downRate > 0.0f && al::isGreaterStep(this, 0x1E)) {
        if (!al::isActiveCamera(mOverheadCamera)) al::startCamera(mOverheadCamera);
        return;
    }
    ((sead::Vector3f*)((s32)b98 + 0x70))->setMul(mLaunchDir, 500.0f);
    copy<3>((void*)((s32)b98 + 0x24), (void*)((s32)b98 + 0x70));
    ((sead::Vector3f*)((s32)b98 + 0x70))->setSub(*(sead::Vector3f*)((s32)b98 + 0x64), *(sead::Vector3f*)((s32)b98 + 0x24));
    copy<3>((void*)((s32)b98 + 0x18), (void*)((s32)b98 + 0x70));
    ((sead::Vector3f*)((s32)b98 + 0x70))->setMul(*(sead::Vector3f*)((s32)b98 + 0x30), 0.0f);
    copy<3>((void*)((s32)b98 + 0xC), (void*)((s32)b98 + 0x70));
    ((sead::Vector3f*)((s32)b98 + 0x70))->setAdd(*(sead::Vector3f*)((s32)b98 + 0x18), *(sead::Vector3f*)((s32)b98 + 0xC));
    s32 v13 = field<s32>(b98, 0x70);
    s32 v14 = field<s32>(b98, 0x74);
    s32 v15 = field<s32>(b98, 0x78);
    field<s32>(b98, 0x0) = v13;
    field<s32>(b98, 0x4) = v14;
    field<s32>(b98, 0x8) = v15;
    camera->mPosition.x = flt(v13);
    camera->mPosition.y = flt(v14);
    camera->mPosition.z = flt(v15);
    ((sead::Vector3f*)((s32)b98 + 0x70))->setMul(*(sead::Vector3f*)((s32)b98 + 64), 100.0f);
    copy<3>((void*)((s32)b98 + 0x24), (void*)((s32)b98 + 0x70));
    ((sead::Vector3f*)((s32)b98 + 0x70))->setAdd(*(sead::Vector3f*)((s32)b98 + 0x64), *(sead::Vector3f*)((s32)b98 + 0x24));
    copy<3>((void*)((s32)b98 + 0x18), (void*)((s32)b98 + 0x70));
    ((sead::Vector3f*)((s32)b98 + 0x70))->setMul(*(sead::Vector3f*)((s32)b98 + 0x30), 0.0f);
    copy<3>(b98, (void*)((s32)b98 + 0x70));
    ((sead::Vector3f*)((s32)b98 + 0x70))->setAdd(*(sead::Vector3f*)((s32)b98 + 0x18), *(sead::Vector3f*)b98);
    s32 v16 = field<s32>(b98, 0x70);
    s32 v17 = field<s32>(b98, 0x74);
    s32 v18 = field<s32>(b98, 0x78);
    field<s32>(b98, 0xC) = v16;
    field<s32>(b98, 0x10) = v17;
    field<s32>(b98, 0x14) = v18;
    camera->mLookAt.x = flt(v16);
    camera->mLookAt.y = flt(v17);
    camera->mLookAt.z = flt(v18);
    copy<3>(&camera->mUp, (void*)((s32)b98 + 0x30));
}

void GyroLauncher::updateFly()
{
    sead::Quatf puppetQuat;
    sead::Vector3f backDir;
    sead::Vector3f velocity;
    sead::Vector3f vector;
    sead::Vector3f* vector3f = &rp::getPuppetVelocity(mPlayerPuppet);
    f32 x5 = vector3f->x;
    f32 y = vector3f->y;
    velocity.z = vector3f->z;
    velocity.x = x5;
    velocity.y = y;
    if (!al::isGreaterEqualStep(this, 0x1E)) {
        vector.setMul(al::getGravity(this), 0.2f);
        backDir = vector;
        velocity.setAdd(velocity, backDir);
        velocity.setMul(velocity, 0.999f);
    } else {
        vector.setMul(al::getGravity(this), 1.3f);
        backDir = vector;
        velocity.setAdd(velocity, backDir);
        velocity.setMul(velocity, 0.99f);
    }
    rp::setPuppetVelocity(mPlayerPuppet, velocity);
    rp::movePuppetInAir(mPlayerPuppet);
    f32 courseMiniature = flt((s32)data_0043050C);
    f32 s_00430504 = flt((s32)data_00430504);
    f32 x46 = data_00430508;
    puppetQuat.x = sead::Quatf::unit.x;
    puppetQuat.w = courseMiniature;
    puppetQuat.y = s_00430504;
    puppetQuat.z = x46;
    rp::calcPuppetQuat(&puppetQuat, mPlayerPuppet);
    if (!mIsLandingPredicted) {
        bool isPredicted = isPredictLanding(0x13, 0x14, al::getNerveStep(this));
        mIsLandingPredicted = isPredicted;
        if (isPredicted) {
            rp::startPuppetAction(mPlayerPuppet, sead::SafeString("CannonFlyLand"));
            if (mIsLandingPredicted) goto L5E;
        }
        al::turnQuatUpToDir(&puppetQuat, puppetQuat, rp::getPuppetVelocity(mPlayerPuppet), 1.0f);
        rp::setPuppetQuat(mPlayerPuppet, puppetQuat);
        return;
    }
L5E:;
    sead::Vector3f* vector3f2 = &rp::getPuppetVelocity(mPlayerPuppet);
    backDir.x = -vector3f2->x;
    backDir.y = -vector3f2->y;
    backDir.z = -vector3f2->z;
    al::turnQuatUpToDir(&puppetQuat, puppetQuat, backDir, 1.0f);
    rp::setPuppetQuat(mPlayerPuppet, puppetQuat);
}

// Moves the player ahead step by step and looks whether a floor is hit between the two steps.
bool GyroLauncher::isPredictLanding(s32 startStep, s32 endStep, s32 flyStep)
{
    s32 bd0[38];
    s32 step = flyStep;
    sead::Vector3f* vector3f = &rp::getPuppetTrans(mPlayerPuppet);
    s32 x5 = bits(vector3f->x);
    s32 y = bits(vector3f->y);
    field<s32>(bd0, 0x88) = bits(vector3f->z);
    field<s32>(bd0, 0x80) = x5;
    field<s32>(bd0, 0x84) = y;
    sead::Vector3f* vector3f2 = &rp::getPuppetVelocity(mPlayerPuppet);
    s32 x10 = bits(vector3f2->x);
    s32 y2 = bits(vector3f2->y);
    s32 i = 0;
    field<s32>(bd0, 0x94) = bits(vector3f2->z);
    field<s32>(bd0, 0x8C) = x10;
    field<s32>(bd0, 0x90) = y2;
    field<s32>(bd0, 0x7C) = (s32)&isNotFloorTriangle;
    field<s32>(bd0, 0x78) = (s32)data_003D6DF0;
    if (endStep > 0) {
        for (;;) {
            if (startStep <= i) {
                new ((void*)((s32)bd0 + 0x18)) al::Triangle();
                field<s32>(bd0, 0x4) = (s32)bd0 + 0x78;
                field<s32>(bd0, 0x0) = 0;
                if (al::checkStrikeSphereMove((al::SphereMoveHitInfo*)((s32)bd0 + 8), 1, *(sead::Vector3f*)((s32)bd0 + 128), *(sead::Vector3f*)((s32)bd0 + 0x8C), (al::CollisionPartsFilterBase*)field<s32>(bd0, 0x0), (al::TriangleFilterBase*)field<s32>(bd0, 0x4), 40.0f) != 0) break;
            }
            s32 v6 = step;
            step++;
            if (v6 < 0x1E) {
                ((sead::Vector3f*)((s32)bd0 + 16))->setMul(al::getGravity(this), 0.2f);
                copy<3>((void*)((s32)bd0 + 4), (void*)((s32)bd0 + 16));
                ((sead::Vector3f*)((s32)bd0 + 0x8C))->setAdd(*(sead::Vector3f*)((s32)bd0 + 0x8C), *(sead::Vector3f*)((s32)bd0 + 4));
                ((sead::Vector3f*)((s32)bd0 + 0x8C))->setMul(*(sead::Vector3f*)((s32)bd0 + 0x8C), 0.999f);
            } else {
                ((sead::Vector3f*)((s32)bd0 + 16))->setMul(al::getGravity(this), 1.3f);
                copy<3>(bd0, (void*)((s32)bd0 + 16));
                ((sead::Vector3f*)((s32)bd0 + 0x8C))->setAdd(*(sead::Vector3f*)((s32)bd0 + 0x8C), *(sead::Vector3f*)bd0);
                ((sead::Vector3f*)((s32)bd0 + 0x8C))->setMul(*(sead::Vector3f*)((s32)bd0 + 0x8C), 0.99f);
            }
            ((sead::Vector3f*)((s32)bd0 + 128))->setAdd(*(sead::Vector3f*)((s32)bd0 + 128), *(sead::Vector3f*)((s32)bd0 + 0x8C));
            i++;
            if (i >= endStep) return false;
        }
        return true;
    }
    return false;
}

void GyroLauncher::init(const al::ActorInitInfo& info)
{
    s32 isGuideOn[2];
    al::initActor(this, info);
    void* visionParam = operator new(0x14);
    if (visionParam) {
        field<f32>(visionParam, 0x0) = 60.0f;
        field<f32>(visionParam, 0x4) = 1.0f;
        field<f32>(visionParam, 0x8) = 0.3f;
        field<f32>(visionParam, 0xC) = -1.0f;
        field<f32>(visionParam, 0x10) = -1.0f;
    }
    mVisionParam = (al::CameraParamVision*)visionParam;
    al::CameraTicket* cameraTicket = al::initProgramableCamera(this, "", -1);
    mAimCamera = cameraTicket;
    cameraTicket->mCamera->mVisionParam = mVisionParam;
    mOverheadCamera = al::initObjectCamera(this, info, "\230\353\341\325" /* 俯瞰 */);
    mGyroInput = rp::getGyroInput();
    mLaunchSpeed = 60.0f;
    al::tryGetArg0(&mLaunchSpeed, info);
    al::initNerve(this, &sGyroLauncherNrvWait, 0);
    mGyroGuide = new al::SimpleLayoutAppearWait("\203\127\203\203\203\103\203\215\203\113\203\103\203\150" /* ジャイロガイド */, "GuideGyro", *info.mLayoutInitInfo);
    field<u8>(isGuideOn, 0x0) = 0;
    al::tryGetArg7((bool*)isGuideOn, info);
    if (field<u8>(isGuideOn, 0x0) != 0) {
        void* p4 = operator new(0x34);
        void* p5 = p4;
        if (p5) {
            sead::Vector3f* vector3f = al::getTransPtr(this);
            new (p5) DokanGuide(*info.mLayoutInitInfo, vector3f);
            p4 = p5;
        }
        mDokanGuide = (DokanGuide*)p4;
    }
    makeActorAppeared();
}

void GyroLauncher::kill()
{
    al::LiveActor::kill();
}

void GyroLauncher::control()
{
    s32 floorTouchTimer = mFloorTouchTimer;
    if (floorTouchTimer > 0) mFloorTouchTimer = floorTouchTimer - 1;
    s32 bindTimer = mBindTimer;
    if (bindTimer > 0) mBindTimer = bindTimer - 1;
}

void GyroLauncher::endBind()
{
    sead::Vector3f upDir;
    sead::Quatf puppetQuat;
    sead::Vector3f* vector3f = &al::getGravity(this);
    f32 x5 = -vector3f->y;
    f32 x6 = -vector3f->z;
    upDir.x = -vector3f->x;
    upDir.y = x5;
    upDir.z = x6;
    al::makeQuatUpFront(&puppetQuat, upDir, mLaunchDir);
    rp::setPuppetQuat(mPlayerPuppet, puppetQuat);
    rp::startPuppetAction(mPlayerPuppet, sead::SafeString("LandStiffen"));
    rp::endPuppetAndNull(&mPlayerPuppet, NULL);
    al::endCamera(mAimCamera);
    al::CameraTicket* overheadCamera = mOverheadCamera;
    if (overheadCamera) al::endCamera(overheadCamera);
    if (mFlags.mIsHideModel) al::showModel(this);
    al::validateClipping(this);
    al::validateCollisionParts(this);
    al::setNerve(this, &sGyroLauncherNrvWait);
}

void GyroLauncherNrvBindStart::execute(al::NerveKeeper* a1)
{
    ((GyroLauncher*)a1->mHost)->exeBindStart();
}

GyroLauncher::GyroLauncher(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mPlayerPuppet = NULL;
    mFloorTouchTimer = 0;
    mBindTimer = 0;
    mLaunchSpeed = 0.0f;
    mLaunchDir = *&sead::Vector3f::ez;
    f32 courseMiniature = flt((s32)data_0043050C);
    copy<3>(&mStartQuat, (void*)&sead::Quatf::unit);
    mStartQuat.w = courseMiniature;
    mStartTrans.x = 0.0f;
    mStartTrans.y = 0.0f;
    mStartTrans.z = 0.0f;
    mInsideTrans.x = 0.0f;
    mInsideTrans.y = 0.0f;
    mInsideTrans.z = 0.0f;
    mGyroInput = NULL;
    mAimCamera = NULL;
    mOverheadCamera = NULL;
    mVisionParam = NULL;
    mPrevAimDir.x = 0.0f;
    mPrevAimDir.y = 0.0f;
    mPrevAimDir.z = 0.0f;
    mGyroGuide = NULL;
    mDokanGuide = NULL;
    rp::useCannonScope();
}

f32 al::getSceneCameraFar()
{
    al::getLiveActorKit();
    al::LiveActorKit* liveActorKit2 = al::getLiveActorKit();
    return liveActorKit2->mSceneCameraInfo->mProjection->mFar;
}

f32 al::getSceneCameraNear()
{
    al::getLiveActorKit();
    al::LiveActorKit* liveActorKit2 = al::getLiveActorKit();
    return liveActorKit2->mSceneCameraInfo->mProjection->mNear;
}

void al::makeQuatRotationRate(sead::Quatf* quat, const sead::Vector3f& from, const sead::Vector3f& to, f32 rate)
{
    sead::Vector3f axis;
    f32 angle;
    angle = 0.0f;
    if (al::calcRotationAxisAngle(&axis, &angle, from, to)) {
        makeQuat(quat, &axis, angle * rate);
        return;
    }
    f32 x5 = sead::Quatf::unit.x;
    f32 s_00430504 = flt((s32)data_00430504);
    f32 x6 = data_00430508;
    quat->w = flt((s32)data_0043050C);
    quat->x = x5;
    quat->y = s_00430504;
    quat->z = x6;
}

void GyroLauncher::appear()
{
    al::LiveActor::appear();
}

bool rp::isPuppetTouchAny(PlayerBindPuppet* puppet)
{
    bool isTouch;
    PlayerCollision* collision = puppet->getCollision();
    if (!collision->isOnGround() && !collision->isTouchFrontWall() && !collision->isTouchBackWall() && !collision->isTouchCeiling() && !collision->isTouchRightWall()) {
        isTouch = collision->isTouchLeftWall();
        if (!isTouch) return isTouch;
    }
    isTouch = true;
    return isTouch;
}

bool rp::isPuppetTouchCeiling(PlayerBindPuppet* puppet)
{
    PlayerCollision* collision = puppet->getCollision();
    return collision->isTouchCeiling();
}

void rp::getPuppetWallNormal(sead::Vector3f* outNormal, PlayerBindPuppet* puppet)
{
    PlayerCollisionHit playerCollisionHit;
    PlayerCollision* playerCollision = puppet->getCollision();
    playerCollisionHit.mNormal.x = 0.0f;
    playerCollisionHit.mNormal.y = 0.0f;
    playerCollisionHit.mNormal.z = 0.0f;
    playerCollisionHit.mFloorCode = 0;
    playerCollisionHit.mWallCode = 0;
    playerCollisionHit.mSoundCode = 0;
    playerCollisionHit.mCollisionParts = NULL;
    if (!playerCollision->isTouchFrontWall()) {
        if (!playerCollision->isTouchBackWall()) {
            if (!playerCollision->isTouchRightWall()) {
                if (playerCollision->isTouchLeftWall()) playerCollision->getLeftWallHit(&playerCollisionHit);
            } else {
                playerCollision->getRightWallHit(&playerCollisionHit);
            }
        } else {
            playerCollision->getBackWallHit(&playerCollisionHit);
        }
    } else {
        playerCollision->getFrontWallHit(&playerCollisionHit);
    }
    *outNormal = playerCollisionHit.mNormal;
}

void rp::useCannonScope()
{
    rp::getCommonLayoutHolder()->mIsUseCannonScope = true;
}

void rp::getPuppetCeilingNormal(sead::Vector3f* outNormal, PlayerBindPuppet* puppet)
{
    PlayerCollisionHit playerCollisionHit;
    PlayerCollision* collision = puppet->getCollision();
    playerCollisionHit.mNormal.x = 0.0f;
    playerCollisionHit.mNormal.y = 0.0f;
    playerCollisionHit.mNormal.z = 0.0f;
    playerCollisionHit.mFloorCode = 0;
    playerCollisionHit.mWallCode = 0;
    playerCollisionHit.mSoundCode = 0;
    playerCollisionHit.mCollisionParts = NULL;
    collision->getCeilingHit(&playerCollisionHit);
    *outNormal = playerCollisionHit.mNormal;
}

al::CameraTicket* al::initProgramableCamera(al::LiveActor* actor, const char* cameraName, s32 interpoleFrame)
{
    al::CameraTicket* cameraTicket = al::initObjectCamera(actor, 0, cameraName);
    al::createCamera(cameraTicket, "Programable", -1);
    al::Camera* camera2 = cameraTicket->mCamera;
    camera2->invalidateAngleParams();
    al::setCameraInterpoleFrame(camera2, interpoleFrame);
    return cameraTicket;
}

void GyroLauncherNrvInside::execute(al::NerveKeeper* a1)
{
    GyroLauncher* host = (GyroLauncher*)a1->mHost;
    if (al::isFirstStep(host)) {
        rp::startPuppetAction(host->mPlayerPuppet, sead::SafeString("DokanIn"));
        rp::setPuppetTrans(host->mPlayerPuppet, host->mInsideTrans);
    }
    if (!rp::isPuppetActionEnd(host->mPlayerPuppet)) return;
    rp::hidePuppetModel(host->mPlayerPuppet);
    al::setNerve(host, &sGyroLauncherNrvReady);
}

void GyroLauncherNrvLand::execute(al::NerveKeeper* a1)
{
    GyroLauncher* host = (GyroLauncher*)a1->mHost;
    if (al::isFirstStep(host)) rp::startPuppetAction(host->mPlayerPuppet, sead::SafeString("LandStiffen"));
    rp::movePuppetOnGround(host->mPlayerPuppet);
    rp::updatePuppetTouchDamageFloor(host->mPlayerPuppet);
    if (!rp::isPuppetActionEnd(host->mPlayerPuppet) && rp::isPuppetOnGround(host->mPlayerPuppet)) return;
    rp::endBindAndPuppetNull(&host->mPlayerPuppet);
    al::validateClipping(host);
    al::validateCollisionParts(host);
    al::setNerve(host, &sGyroLauncherNrvWait);
}

void GyroLauncherNrvWait::execute(al::NerveKeeper* a1)
{
    GyroLauncher* host = (GyroLauncher*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Wait");
    DokanGuide* dokanGuide = host->mDokanGuide;
    if (!dokanGuide) return;
    if (host->mFloorTouchTimer < 3 || host->mBindTimer < 3) {
        dokanGuide->tryEnd();
        return;
    }
    dokanGuide->tryAppear();
}

void GyroLauncherNrvReady::execute(al::NerveKeeper* a1)
{
    GyroLauncher* host = (GyroLauncher*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Ready");
    if (!al::isActionEnd(host)) return;
    al::stopScene(2);
    al::CameraParamVision* visionParam = host->mVisionParam;
    visionParam->mNearClipDistance = al::getSceneCameraNear();
    al::CameraParamVision* visionParam2 = host->mVisionParam;
    visionParam2->mFarClipDistance = al::getSceneCameraFar();
    al::startCameraWithReset(host->mAimCamera);
    rp::hideGuideView3D();
    al::calcFrontDirByQuat(&host->mLaunchDir, al::getQuat(host));
    al::setNerve(host, &sGyroLauncherNrvAim);
}

void GyroLauncherNrvFly::execute(al::NerveKeeper* a1)
{
    ((GyroLauncher*)a1->mHost)->exeFly();
}
