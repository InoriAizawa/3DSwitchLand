#include "MapObj/Telescope.hpp"

#include "Boss/KoopaCameras.hpp"
#include "Boss/KoopaFunction.hpp"
#include "Boss/KoopaStateDemoBattleStart.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/KuriboTail.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Input/GyroInput.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemAppearPopUp.hpp"
#include "Layout/ButtonGroupAddButton.hpp"
#include "Layout/CounterHolderEndHide.hpp"
#include "Layout/DualWipe.hpp"
#include "Layout/GuideView3D.hpp"
#include "Layout/GuideView3DEnable.hpp"
#include "Layout/MessageWindowStart.hpp"
#include "Library/Camera/AnimCameraInit.hpp"
#include "Library/Camera/Camera.hpp"
#include "Library/Camera/CameraCreate.hpp"
#include "Library/Camera/CameraTargetPos.hpp"
#include "Library/Camera/SceneCameraFovy.hpp"
#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/CollisionObj.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/Layout/SimpleLayoutAppearWait.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/AngleHV.hpp"
#include "Library/Math/RotateVec.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Nerve/GyroLauncherNrvAim.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveStepUtil.hpp"
#include "Library/Nerve/PatapataWingWarperNrvEnd.hpp"
#include "Library/Nerve/TelescopeNrvBindStart.hpp"
#include "Library/Nerve/TelescopeNrvLook.hpp"
#include "Library/Nerve/TelescopeNrvLookEnd.hpp"
#include "Library/Nerve/TelescopeNrvLookStart.hpp"
#include "Library/Nerve/TelescopeNrvReaction.hpp"
#include "Library/Nerve/TelescopeNrvReactionTail.hpp"
#include "Library/Nerve/TelescopeNrvReactionTailEnd.hpp"
#include "Library/Nerve/TelescopeNrvStepOff.hpp"
#include "Library/Nerve/TelescopeNrvStepOnto.hpp"
#include "Library/Nerve/TelescopeNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/LinksActorInfo.hpp"
#include "Library/Placement/LinksActorInit.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/ProjectionScreenPos.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Sound/Se.hpp"
#include "Library/Sound/SeHoldByName.hpp"
#include "Library/Sound/SeVolume.hpp"
#include "Library/Sound/SoundVolumeControl.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/BeatBlockAppear.hpp"
#include "MapObj/GyroLauncherParts.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Math/Vector.hpp"
#include "Npc/KinopioTelescope.hpp"
#include "Player/IUsePlayerInputFrame.hpp"
#include "Player/PlayerBindPuppet.hpp"
#include "Player/PlayerFireBall.hpp"
#include "Player/PlayerFireBallExeMove.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerPuppet.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/PuppetFunction.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Raw.hpp"
#include "Scene/CourseSelectStateStart.hpp"
#include "System/ApplicationQuit.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"

extern u8 data_003CB524[];
extern u8 data_003CB58C[];
extern u8 data_003CB598[];
extern u8 data_003CB5AC[];

// For that many frames the player's input does nothing after the puppet is let go.
void rp::setPuppetInputInvalidFrame(PlayerBindPuppet* puppet, s32 frame)
{
    IUsePlayerInputFrame* inputTriggerResetter = puppet->getInputTriggerResetter();
    inputTriggerResetter->setInvalidFrame(frame);
}

al::CameraTicket* rp::initObjectProgramableCamera(al::LiveActor* actor, const al::ActorInitInfo& info, const char* name, s32 interpoleFrame)
{
    s32 cameraId = rp::getCameraIdArg(info);
    if (cameraId < 0) cameraId = 0;
    al::CameraTicket* cameraTicket = al::initObjectCamera(actor, cameraId, name);
    al::createCamera(cameraTicket, "Programable", -1);
    al::Camera* camera_ = cameraTicket->mCamera;
    camera_->invalidateAngleParams();
    al::setCameraInterpoleFrame(camera_, interpoleFrame);
    return cameraTicket;
}

bool Telescope::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    sead::Vector3f frontDir;
    sead::Vector3f standPosWork;
    sead::Vector3f frontOffset;
    sead::Vector3f standPos;
    sead::Vector3f frontOffsetWork;
    bool isReceived;
    if (!rp::isMsgBindStart(msg)) {
        if (!rp::isMsgBindInit(msg)) {
            if (rp::isMsgBindCancel(msg)) {
                endLook();
                return true;
            }
            if (!al::isSensorBindable(self) && !al::isNerve(this, &sTelescopeNrvBindStart) && !al::isNerve(this, &sTelescopeNrvLookStart) && !al::isNerve(this, &sTelescopeNrvLook) && !al::isNerve(this, &sTelescopeNrvLookEnd)) {
                if (al::isMsgPlayerFloorTouch(msg)) {
                    al::setNerve(this, &sTelescopeNrvStepOnto);
                    return true;
                }
                if (!al::isNerve(this, &sTelescopeNrvStepOnto)) {
                    if (!al::isMsgPlayerFireBallAttack(msg) && !al::isMsgPlayerBoomerangReflect(msg) && !al::isMsgKickKouraReflect(msg)) {
                        isReceived = al::isMsgPlayerTailAttack(msg);
                        if (!isReceived) return isReceived;
                        if (!al::isNerve(this, &sTelescopeNrvReactionTail)) {
                            rp::startHitReactionAttackerByMsg(msg, self, other);
                            rp::startHitReactionBlowHitByMsg(msg, this, other, self);
                            al::setNerve(this, &sTelescopeNrvReactionTail);
                            return true;
                        }
                    } else {
                        al::setNerve(this, &sTelescopeNrvReaction);
                        if (!al::isMsgPlayerFireBallAttack(msg)) {
                            rp::startHitReactionAttackerByMsg(msg, self, other);
                            rp::startHitReactionBlowHitByMsg(msg, this, other, self);
                            return true;
                        }
                        if (rp::reflectFireBall(other, self)) {
                            rp::startHitReactionAttackerByMsg(msg, self, other);
                            rp::startHitReactionBlowHitByMsg(msg, this, other, self);
                        }
                    }
                }
            }
            return false;
        }
        mPuppet = rp::startPlayerPuppet(self, other);
        rp::startPuppetAction(mPuppet, sead::SafeString("Wait"));
        frontDir = *&sead::Vector3f::ez;
        al::calcFrontDir(&frontDir, this);
        sead::Vector3f* actorTrans = &al::getTrans(this);
        frontOffsetWork.setMul(frontDir, 90.0f);
        frontOffset = frontOffsetWork;
        standPosWork.setSub(*actorTrans, frontOffset);
        standPos = standPosWork;
        rp::setPuppetTrans(mPuppet, standPos);
        rp::setPuppetVelocity(mPuppet, sead::Vector3f::zero);
        rp::hideCounterCoin();
        rp::invalidateStageOperation();
        mPrevSoundListenerPoser = al::setSoundListenerPoser("\203\112\203\201\203\211\210\312\222\165\203\111\203\164\203\132\203\142\203\147Fovy" /* カメラ位置オフセットFovy */);
        al::setNerve(this, &sTelescopeNrvBindStart);
        isReceived = true;
        return isReceived;
    }
    return true;
}

void Telescope::startLook()
{
    f32 fovyDegree = al::getSceneCameraFovyDegree();
    mFovyMax = fovyDegree;
    mVisionParam->mFovyDegree = fovyDegree;
    mVisionParam->mStereovisionDepth = 0.5f;
    al::startCameraWithReset(mCameraTicket);
    mGyroInput->setMagnification(3.0f);
    mGyroInput->mStickSpeed = 3.0f;
    mGyroInput->reset(-15.0f);
    mGyroInput->reset();
    f32 zeroX = sead::Vector3f::zero.x;
    f32 zeroY = sead::Vector3f::zero.y;
    mPrevDir.z = sead::Vector3f::zero.z;
    mPrevDir.x = zeroX;
    mPrevDir.y = zeroY;
    rp::hidePuppetModel(mPuppet);
    if (mTargetNum > 0) {
        s32 i = 0;
        do {
            al::LiveActor* target = mTargets[i];
            target->makeActorAppeared();
            i++;
        } while (mTargetNum > i);
    }
    rp::stopTimeLimit();
    rp::hideGuideView3D();
    al::hideModel(this);
    al::invalidateClipping(this);
    if (al::isValidStageSwitchA(&((al::IUseStageSwitch&)*this))) al::onStageSwitchA(&((al::IUseStageSwitch&)*this));
    al::SimpleLayoutAppearWait* scopeLayout = mScopeLayout;
    scopeLayout->appear();
    al::SimpleLayoutAppearWait* guideLayout = mGuideLayout;
    guideLayout->appear();
    al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeSyTelescopeInto");
}

void Telescope::updateCamera(const sead::Vector3f& dir, f32 rate)
{
    s32 vectors[22];
    f32 restRate = 1.0f - rate;
    sead::Vector3f* actorTrans = &al::getTrans(this);
    field<f32>(vectors, 0x30) = 0.0f;
    field<f32>(vectors, 0x34) = 300.0f;
    field<f32>(vectors, 0x38) = 0.0f;
    ((sead::Vector3f*)((s32)vectors + 0x48))->setAdd(*actorTrans, *(sead::Vector3f*)((s32)vectors + 0x30));
    copy<3>((void*)((s32)vectors + 0x24), (void*)((s32)vectors + 0x48));
    ((sead::Vector3f*)((s32)vectors + 0x48))->setMul(dir, 1000.0f);
    copy<3>(vectors, (void*)((s32)vectors + 0x48));
    ((sead::Vector3f*)((s32)vectors + 0x48))->setAdd(*(sead::Vector3f*)((s32)vectors + 0x24), *(sead::Vector3f*)vectors);
    copy<3>((void*)((s32)vectors + 0x3C), (void*)((s32)vectors + 0x48));
    al::Camera* camera = mCameraTicket->mCamera;
    ((sead::Vector3f*)((s32)vectors + 0x48))->setMul(*(sead::Vector3f*)((s32)vectors + 0x24), rate);
    copy<3>((void*)((s32)vectors + 0x18), (void*)((s32)vectors + 0x48));
    ((sead::Vector3f*)((s32)vectors + 0x48))->setMul(camera->mPosition, restRate);
    copy<3>((void*)((s32)vectors + 0xC), (void*)((s32)vectors + 0x48));
    ((sead::Vector3f*)((s32)vectors + 0x48))->setAdd(*(sead::Vector3f*)((s32)vectors + 0x18), *(sead::Vector3f*)((s32)vectors + 0xC));
    s32 positionX = field<s32>(vectors, 0x48);
    s32 positionY = field<s32>(vectors, 0x4C);
    s32 positionZ = field<s32>(vectors, 0x50);
    field<s32>(vectors, 0x0) = positionX;
    field<s32>(vectors, 0x4) = positionY;
    field<s32>(vectors, 0x8) = positionZ;
    camera->mPosition.x = flt(positionX);
    camera->mPosition.y = flt(positionY);
    camera->mPosition.z = flt(positionZ);
    ((sead::Vector3f*)((s32)vectors + 0x48))->setMul(*(sead::Vector3f*)((s32)vectors + 0x3C), rate);
    copy<3>((void*)((s32)vectors + 0x18), (void*)((s32)vectors + 0x48));
    ((sead::Vector3f*)((s32)vectors + 0x48))->setMul(camera->mLookAt, restRate);
    copy<3>(vectors, (void*)((s32)vectors + 0x48));
    ((sead::Vector3f*)((s32)vectors + 0x48))->setAdd(*(sead::Vector3f*)((s32)vectors + 0x18), *(sead::Vector3f*)vectors);
    s32 lookAtX = field<s32>(vectors, 0x48);
    s32 lookAtY = field<s32>(vectors, 0x4C);
    s32 lookAtZ = field<s32>(vectors, 0x50);
    field<s32>(vectors, 0xC) = lookAtX;
    field<s32>(vectors, 0x10) = lookAtY;
    field<s32>(vectors, 0x14) = lookAtZ;
    camera->mLookAt.x = flt(lookAtX);
    camera->mLookAt.y = flt(lookAtY);
    camera->mLookAt.z = flt(lookAtZ);
    f32 upX = sead::Vector3f::ey.x;
    f32 upY = flt((s32)data_004305D8);
    camera->mUp.z = data_004305DC;
    camera->mUp.x = upX;
    camera->mUp.y = upY;
}

void Telescope::makeActorDead()
{
    al::LiveActor::makeActorDead();
    al::CollisionObj* collisionObj = mCollisionObj;
    collisionObj->makeActorDead();
}

void Telescope::makeActorAppeared()
{
    al::LiveActor::makeActorAppeared();
    al::CollisionObj* collisionObj = mCollisionObj;
    collisionObj->makeActorAppeared();
}

void Telescope::updateLook()
{
    s32 lookDir[7];
    if (!al::isPadHoldL(0)) {
        if (al::isPadHoldR(0)) {
            al::CameraParamVision* visionParam = mVisionParam;
            f32 fovyMin = mFovyMin;
            f32 fovyMax = mFovyMax;
            f32 narrowFovy = visionParam->mFovyDegree - 0.8f;
            if (narrowFovy < fovyMin) {
                narrowFovy = fovyMin;
            } else if (narrowFovy > fovyMax) {
                narrowFovy = fovyMax;
            }
            visionParam->mFovyDegree = narrowFovy;
            if (narrowFovy > mFovyMin) {
                new ((void*)((s32)lookDir + 16)) sead::SafeString("SeSyLvTelescopeZoomOut");
                al::holdSeByNameWithPitchAndVolume(&((al::IUseAudioKeeper&)*this), "SeSyLvTelescopeZoomOut", (60.0f - narrowFovy) * 0.04f, 1.0f);
            }
        }
    } else {
        al::CameraParamVision* visionParam2 = mVisionParam;
        f32 fovyMin2 = mFovyMin;
        f32 fovyMax2 = mFovyMax;
        f32 wideFovy = visionParam2->mFovyDegree + 0.8f;
        if (wideFovy < fovyMin2) {
            wideFovy = fovyMin2;
        } else if (wideFovy > fovyMax2) {
            wideFovy = fovyMax2;
        }
        visionParam2->mFovyDegree = wideFovy;
        if (wideFovy < mFovyMax) {
            new ((void*)((s32)lookDir + 16)) sead::SafeString("SeSyLvTelescopeZoomIn");
            al::holdSeByNameWithPitchAndVolume(&((al::IUseAudioKeeper&)*this), "SeSyLvTelescopeZoomIn", (60.0f - wideFovy) * 0.04f, 1.0f);
        }
    }
    al::CameraParamVision* visionParam3 = mVisionParam;
    f32 fovyMin3 = mFovyMin;
    f32 zoomRate = (visionParam3->mFovyDegree - fovyMin3) / (mFovyMax - fovyMin3);
    visionParam3->mStereovisionDepth = zoomRate * 0.5f;
    f32 magnification = 0.5f + zoomRate * 2.5f;
    mGyroInput->setMagnification(magnification);
    mGyroInput->mStickSpeed = magnification;
    mGyroInput->update();
    GyroInput* gyroInput = mGyroInput;
    s32 inputDirX = bits(gyroInput->mFrontDir.x);
    s32 inputDirY = bits(gyroInput->mFrontDir.y);
    field<s32>(lookDir, 0x8) = bits(gyroInput->mFrontDir.z);
    field<s32>(lookDir, 0x0) = inputDirX;
    field<s32>(lookDir, 0x4) = inputDirY;
    f32 yawMax = mYawMax;
    mGyroInput->limitDirection((sead::Vector3f*)lookDir, -yawMax, yawMax, -65.0f, 65.0f);
    sead::Quatf* actorQuat = &al::getQuat(this);
    f32 quatY = actorQuat->y;
    f32 dirZ = field<f32>(lookDir, 0x8);
    f32 dirX = field<f32>(lookDir, 0x0);
    f32 quatX = actorQuat->x;
    f32 quatZ = actorQuat->z;
    f32 dirY = field<f32>(lookDir, 0x4);
    f32 quatW = actorQuat->w;
    f32 rotX = quatY * dirZ - quatZ * dirY + quatW * dirX;
    f32 rotW = -(quatX * dirX) - quatY * dirY - quatZ * dirZ;
    f32 rotY = quatZ * dirX - quatX * dirZ + quatW * dirY;
    f32 rotZ = quatX * dirY - quatY * dirX + quatW * dirZ;
    field<f32>(lookDir, 0x0) = rotX * quatW - rotY * quatZ + rotZ * quatY - rotW * quatX;
    field<f32>(lookDir, 0x4) = rotY * quatW + rotX * actorQuat->z - rotZ * actorQuat->x - rotW * actorQuat->y;
    field<f32>(lookDir, 0x8) = rotY * actorQuat->x - rotX * actorQuat->y + rotZ * actorQuat->w - rotW * actorQuat->z;
    updateCamera(*(sead::Vector3f*)lookDir, 0.5f);
    f32 dot = field<f32>(lookDir, 0x0) * mPrevDir.x + field<f32>(lookDir, 0x4) * mPrevDir.y + field<f32>(lookDir, 0x8) * mPrevDir.z;
    crossProduct((sead::Vector3f*)((s32)lookDir + 0xC), (sead::Vector3f*)lookDir, &mPrevDir);
    f32 crossX = field<f32>(lookDir, 0xC);
    f32 crossY = field<f32>(lookDir, 0x10);
    f32 crossZ = field<f32>(lookDir, 0x14);
    f32 angle = atan2F(__builtin_sqrtf(crossX * crossX + crossY * crossY + crossZ * crossZ), dot);
    f32 fovyDegree = mVisionParam->mFovyDegree;
    if (angle >= 0.0001f) {
        f32 angleRate = angle / fovyDegree;
        f32 absAngleRate = angleRate;
        if (!(angleRate > 0.0f)) absAngleRate = -absAngleRate;
        f32 moveVolume = absAngleRate * 0.45454544f * 50.0f * 30.0f;
        if (moveVolume < 0.0f) {
            moveVolume = 0.0f;
        } else if (moveVolume > 1.15f) {
            moveVolume = 1.15f;
        }
        f32 seVolume = moveVolume;
        if (!(angleRate > 0.0f)) angleRate = -angleRate;
        f32 seTempo = 0.1f + angleRate * 0.35714287f * 50.0f * 30.0f;
        if (seTempo < 0.0f) {
            seTempo = 0.0f;
        } else if (seTempo > 2.0f) {
            seTempo = 2.0f;
        }
        if (seVolume > 0.2f) {
            al::Se* moveSe = al::holdSeByName(&((al::IUseAudioKeeper&)*this), "SeSyLvTelescopeMove", 2);
            al::setSeVolume((al::SoundVolumeControl*)moveSe, seVolume);
            moveSe->mTempoRatio = seTempo;
        }
    }
    mPrevDir.x = field<f32>(lookDir, 0x0);
    mPrevDir.y = field<f32>(lookDir, 0x4);
    mPrevDir.z = field<f32>(lookDir, 0x8);
}

void Telescope::init(const al::ActorInitInfo& info)
{
    void* target;
    al::initActor(this, info);
    void* collisionObj = operator new(0x60);
    void* newCollisionObj = collisionObj;
    if (newCollisionObj) {
        sead::Matrix34f* spineMtx = al::getJointMtxPtr(this, "Spine1");
        new (newCollisionObj) al::CollisionObj(this, info, "TelescopeBody", al::getHitSensor(this, "Body"), spineMtx);
        collisionObj = newCollisionObj;
    }
    mCollisionObj = (al::CollisionObj*)collisionObj;
    al::initCreateActorNoPlacementInfo((al::LiveActor*)collisionObj, info);
    mScopeLayout = new al::SimpleLayoutAppearWait("\221\157\212\341\213\276\203\130\203\122\201\133\203\166" /* 双眼鏡スコープ */, "GameTelescope", *info.mLayoutInitInfo);
    mGuideLayout = new al::SimpleLayoutAppearWait("\203\127\203\203\203\103\203\215\203\113\203\103\203\150" /* ジャイロガイド */, "GuideGyro", *info.mLayoutInitInfo);
    mCameraTicket = rp::initObjectProgramableCamera(this, info, "", -1);
    void* visionParam = operator new(0x14);
    if (visionParam) {
        field<f32>(visionParam, 0x0) = mFovyMax;
        field<f32>(visionParam, 0x4) = 1.0f;
        field<f32>(visionParam, 0x8) = 0.5f;
        field<f32>(visionParam, 0xC) = -1.0f;
        field<f32>(visionParam, 0x10) = -1.0f;
    }
    mVisionParam = (al::CameraParamVision*)visionParam;
    mCameraTicket->mCamera->mVisionParam = (al::CameraParamVision*)visionParam;
    al::tryGetArg0(&mFovyMin, info);
    al::tryGetArg1(&mYawMax, info);
    s32 targetNum = al::calcLinkChildNum(info);
    mTargetNum = targetNum;
    if (targetNum > 0) {
        mTargets = (al::LiveActor**)operator new[](targetNum << 2);
        for (s32 i = 0; mTargetNum > i; i++) {
            if (!al::isEqualString(al::getLinksActorObjectName(info, i), "KinopioTelescope")) {
                target = operator new(0x64);
                if (target) {
                    new (target) al::MapObjActor("\226\135\211\223\213\276\203\136\201\133\203\121\203\142\203\147" /* 望遠鏡ターゲット */);
                    field<s32>(target, 0x60) = 0;
                    field<s32>(target, 0x0) = (s32)data_003CB524;
                    field<s32>(target, 0x4) = (s32)data_003CB58C;
                    field<s32>(target, 0x8) = (s32)data_003CB598;
                    field<s32>(target, 0xC) = (s32)data_003CB5AC;
                }
            } else {
                target = new KinopioTelescope("\203\114\203\155\203\163\203\111\201\151\226\135\211\223\213\276\201\152" /* キノピオ（望遠鏡） */);
            }
            mTargets[i] = (al::LiveActor*)target;
            al::initLinksActor(mTargets[i], info, i);
        }
    }
    al::initStageSwitchWriteA(&((al::IUseStageSwitch&)*this), info);
    al::initNerve(this, &sTelescopeNrvWait, 0);
    makeActorAppeared();
}

void TelescopeNrvLookEnd::execute(al::NerveKeeper* a1)
{
    ((Telescope*)a1->mHost)->endLook();
}

void Telescope::endLook()
{
    sead::Vector3f upDir;
    sead::Vector3f frontDir;
    sead::Vector3f standPosWork;
    sead::Vector3f frontOffset;
    sead::Vector3f standPos;
    sead::Quatf standQuat;
    sead::Vector3f frontOffsetWork;
    frontDir = *&sead::Vector3f::ez;
    al::calcFrontDir(&frontDir, this);
    sead::Vector3f* actorTrans = &al::getTrans(this);
    frontOffsetWork.setMul(frontDir, 250.0f);
    frontOffset = frontOffsetWork;
    standPosWork.setSub(*actorTrans, frontOffset);
    standPos = standPosWork;
    rp::setPuppetTrans(mPuppet, standPos);
    sead::Vector3f* gravity = &al::getGravity(this);
    f32 upY = -gravity->y;
    f32 upZ = -gravity->z;
    upDir.x = -gravity->x;
    upDir.y = upY;
    upDir.z = upZ;
    al::makeQuatUpFront(&standQuat, upDir, frontDir);
    rp::setPuppetQuat(mPuppet, standQuat);
    rp::startPuppetAction(mPuppet, sead::SafeString("Wait"));
    rp::showPuppetModel(mPuppet);
    rp::setPuppetInputInvalidFrame(mPuppet, 1);
    rp::endBindAndPuppetNull(&mPuppet);
    al::endCamera(mCameraTicket);
    al::requestCameraReset();
    al::showModel(this);
    al::validateClipping(this);
    if (mTargetNum > 0) {
        s32 i = 0;
        do {
            al::LiveActor* target = mTargets[i];
            target->makeActorDead();
            i++;
        } while (mTargetNum > i);
    }
    rp::restartTimeLimit();
    if (al::isValidStageSwitchA(&((al::IUseStageSwitch&)*this))) al::offStageSwitchA(&((al::IUseStageSwitch&)*this));
    al::SimpleLayoutAppearWait* scopeLayout = mScopeLayout;
    scopeLayout->kill();
    al::SimpleLayoutAppearWait* guideLayout = mGuideLayout;
    guideLayout->kill();
    rp::endHideCounterCoin();
    rp::validateSceneInput();
    rp::enableGuideView3D();
    al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeSyTelescopeGoOut");
    rp::changeBgmVolume(0, 0x14);
    al::setSoundListenerPoser(mPrevSoundListenerPoser);
    mPrevSoundListenerPoser = NULL;
    al::setNerve(this, &sTelescopeNrvWait);
}

Telescope::Telescope(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mPuppet = NULL;
    mGyroInput = NULL;
    mScopeLayout = NULL;
    mGuideLayout = NULL;
    mCameraTicket = NULL;
    mVisionParam = NULL;
    mTargets = NULL;
    mTargetNum = 0;
    mFovyMin = 5.0f;
    mFovyMax = 45.0f;
    mYawMax = 60.0f;
    f32 zeroY = sead::Vector3f::zero.y;
    f32 zeroZ = sead::Vector3f::zero.z;
    mPrevDir.x = sead::Vector3f::zero.x;
    mPrevDir.y = zeroY;
    mCollisionObj = NULL;
    mPrevDir.z = zeroZ;
    mPrevSoundListenerPoser = NULL;
    mGyroInput = rp::getGyroInput();
}

void TelescopeNrvLook::execute(al::NerveKeeper* a1)
{
    Telescope* host = (Telescope*)a1->mHost;
    host->updateLook();
    if (!al::isPadTriggerAnyABXY(0)) return;
    al::stopScene(3);
    al::setNerve(host, &sTelescopeNrvLookEnd);
}

void TelescopeNrvWait::execute(al::NerveKeeper* a1)
{
    Telescope* host = (Telescope*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::tryStartAction(host, "Wait");
}

void TelescopeNrvBindStart::execute(al::NerveKeeper* a1)
{
    sead::Vector3f frontDir;
    sead::Vector3f puppetDir;
    Telescope* host = (Telescope*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Press");
    frontDir = *&sead::Vector3f::ez;
    al::calcFrontDir(&frontDir, host);
    sead::Vector3f* puppetFront = &rp::getPuppetFront(host->mPuppet);
    f32 puppetFrontX = puppetFront->x;
    f32 puppetFrontY = puppetFront->y;
    puppetDir.z = puppetFront->z;
    puppetDir.x = puppetFrontX;
    puppetDir.y = puppetFrontY;
    if (al::isReverseDirection(frontDir, puppetDir, 0.01f)) al::rotateVectorDegreeY(&puppetDir, -5.0f);
    al::rotateVecToVec(&puppetDir, &puppetDir, &frontDir, 30.0f);
    rp::setPuppetFront(host->mPuppet, puppetDir);
    if (al::isActionEnd(host)) al::setNerve(host, &sTelescopeNrvLookStart);
}

void TelescopeNrvStepOnto::execute(al::NerveKeeper* a1)
{
    Telescope* host = (Telescope*)a1->mHost;
    if (al::isFirstStep(host) && !al::isEqualString(al::getPlayingSklAnimName(host, 0), "StepOnto")) al::tryStartAction(host, "StepOnto");
    if (!al::isStep(host, 3)) return;
    al::setNerve(host, &sTelescopeNrvStepOff);
}

void TelescopeNrvLookStart::execute(al::NerveKeeper* a1)
{
    sead::Vector3f frontDir;
    Telescope* host = (Telescope*)a1->mHost;
    if (al::isFirstStep(host)) {
        host->startLook();
        rp::changeBgmVolume(2, 0x14);
    }
    frontDir = *&sead::Vector3f::ez;
    al::calcFrontDir(&frontDir, host);
    host->updateCamera(frontDir, 1.0f);
    if (al::isStep(host, 0xF)) al::setNerve(host, &sTelescopeNrvLook);
}

void TelescopeNrvStepOff::execute(al::NerveKeeper* a1)
{
    Telescope* host = (Telescope*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "StepOff");
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sTelescopeNrvWait);
}

void TelescopeNrvReaction::execute(al::NerveKeeper* a1)
{
    Telescope* host = (Telescope*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Reaction");
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sTelescopeNrvWait);
}

void TelescopeNrvReactionTailEnd::execute(al::NerveKeeper* a1)
{
    Telescope* host = (Telescope*)a1->mHost;
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sTelescopeNrvWait);
}

void TelescopeNrvReactionTail::execute(al::NerveKeeper* a1)
{
    Telescope* host = (Telescope*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "ReactionTail");
    if (!al::isActionEnd(host) && !al::isStep(host, 0xF)) return;
    al::setNerve(host, &sTelescopeNrvReactionTailEnd);
}
