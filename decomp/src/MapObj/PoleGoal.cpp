#include "MapObj/PoleGoal.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Demo/DemoEndRoll.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/EnemyAttackCylinder.hpp"
#include "Enemy/GhostPlayerRecorder.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/CoinCharger.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemAppearPopUp.hpp"
#include "Layout/FileInfo.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Camera/AnimCamera.hpp"
#include "Library/Camera/Camera.hpp"
#include "Library/Camera/CameraCreate.hpp"
#include "Library/Camera/CameraTargetPos.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/SphereInterpolator.hpp"
#include "Library/Effect/EffectEmitAtPos.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/HitCylinderSensor.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorInitArchiveSuffix.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/LerpValue.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Nerve/MarioFlagNrvStop.hpp"
#include "Library/Nerve/MarioFlagNrvUp.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PatapataWingWarperNrvEnd.hpp"
#include "Library/Nerve/PoleGoalNrvCatch.hpp"
#include "Library/Nerve/PoleGoalNrvFall.hpp"
#include "Library/Nerve/PoleGoalNrvFallEnd.hpp"
#include "Library/Nerve/PoleGoalNrvPoleWait.hpp"
#include "Library/Nerve/PoleGoalNrvTop.hpp"
#include "Library/Nerve/PoleGoalNrvTurn.hpp"
#include "Library/Nerve/PoleGoalNrvWait.hpp"
#include "Library/Nerve/ProductStateStageNrvDestroy.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Resource/GraphicsFileSetup.hpp"
#include "Library/Resource/Resource.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Library/Scene/SceneObjHolderGetObj.hpp"
#include "Library/Sead/ProjectionScreenPos.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Stage/StageSwitchTryOn.hpp"
#include "MapObj/GyroLauncherParts.hpp"
#include "MapObj/KickStone.hpp"
#include "MapObj/LavaGeyser.hpp"
#include "MapObj/MarioFlag.hpp"
#include "MapObj/PoleGoalType.hpp"
#include "MapObj/PropellerBlock.hpp"
#include "MapObj/RestartObj.hpp"
#include "Math/Vector.hpp"
#include "Npc/Peach.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PlayerActor.hpp"
#include "Player/PlayerArchiveNamesGet.hpp"
#include "Player/PlayerBindPuppet.hpp"
#include "Player/PlayerModelHolder.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerPuppet.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Player/PlayerVelocityGet.hpp"
#include "Player/PlayerWearBox.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/PuppetFunction.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Raw.hpp"
#include "Save/GameDataCommonWrite.hpp"
#include "Save/GameDataCourseCtor.hpp"
#include "Save/GameDataFlag.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Sequence/PlaySessionAddCoin.hpp"
#include "Sound/HeadphoneFilter.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "System/Heap.hpp"
#include "System/PhotoDatabase.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void rp::setGoalHeightRate(s32 rate)
{
    PlaySession* playSession = getPlaySession();
    s32 courseIndex = playSession->mCourseIndex;
    GameDataFile* currentFile = getGameDataHolder()->getCurrentFile();
    s32 clampedRate = rate;
    if (clampedRate < 0) {
        clampedRate = 0;
    } else if (clampedRate > 0x64) {
        clampedRate = 0x64;
    }
    GameDataCourse* courses = currentFile->mCourses;
    s32 v2 = (s8)clampedRate;
    if ((u32)currentFile->mCourseNum > (u32)courseIndex) courses = &courses[courseIndex];
    courses->mGoalHeightRate = v2;
}

const char* rp::getGoalFlagAnimName()
{
    return rp::getGoalFlagAnimNameByCourse(getPlaySession()->mCourseIndex);
}

void rp::sendMsgGoalKill(al::HitSensor* receiver, al::HitSensor* sender)
{
    al::LiveActor* parentActor = receiver->mParentActor;
    parentActor->receiveMsg(0x3D, sender, receiver);
}

bool al::isMsg62(u32 msg)
{
    return (s32)msg == 0x3E ? 1 : 0;
}

al::Resource* al::getAnimResource(al::LiveActor* actor)
{
    return actor->mModelKeeper->mModelCtr->getAnimResource();
}

al::CameraTicket* al::initAnimCamera(al::LiveActor* actor, const char* animName, s32 interpoleFrame, f32 stereovisionDistance, f32 stereovisionDepth)
{
    al::Resource* resource = al::getAnimResource(actor);
    al::CameraTicket* cameraTicket = al::initObjectCamera(actor, 0, animName);
    al::createCamera(cameraTicket, "Anim", -1);
    al::Camera* camera2 = cameraTicket->mCamera;
    ((al::AnimCamera*)camera2)->initAnim(resource, animName, actor->getBaseMtx(), stereovisionDistance, stereovisionDepth, -1.0f, -1.0f);
    camera2->invalidateAngleParams();
    al::setCameraInterpoleFrame(camera2, interpoleFrame);
    return cameraTicket;
}

// Whose flag is up there; it is golden when the top was reached.
const char* rp::getGoalFlagAnimNameByCourse(s32 courseIndex)
{
    s32 isGolden;
    if (getGameDataHolder()->getCurrentFile()->getGoalHeightRate(courseIndex) == 0x64) {
        isGolden = 1;
    } else {
        isGolden = 0;
    }
    if (!getGameDataHolder()->getCurrentFile()->isClearMario(courseIndex) || getGameDataHolder()->getCurrentFile()->isClearLuigi(courseIndex)) {
        if (!getGameDataHolder()->getCurrentFile()->isClearLuigi(courseIndex) || getGameDataHolder()->getCurrentFile()->isClearMario(courseIndex)) {
            if (!getGameDataHolder()->getCurrentFile()->isClearLuigi(courseIndex) || !getGameDataHolder()->getCurrentFile()->isClearMario(courseIndex)) return NULL;
            GameDataHolder* gameDataHolder = getGameDataHolder();
            if (!gameDataHolder->mCommonData->mIsInTitle) {
                GameDataFile* currentFile8 = getGameDataHolder()->getCurrentFile();
                if (currentFile8->mIsLuigi) {
                    if (isGolden == 0) return "Luigi";
                    return "LuigiGolden";
                }
            }
            if (isGolden == 0) return "Mario";
            return "MarioGolden";
        }
        if (isGolden != 0) return "LuigiGolden";
        return "Luigi";
    }
    if (isGolden != 0) return "MarioGolden";
    return "Mario";
}

bool GameDataFile::isClearMario(s32 courseIndex)
{
    GameDataCourse* courses = mCourses;
    if ((u32)mCourseNum > (u32)courseIndex) courses = &courses[courseIndex];
    return courses->mFlags->isOn("\203\175\203\212\203\111\203\116\203\212\203\101" /* マリオクリア */);
}

bool GameDataFile::isClearLuigi(s32 courseIndex)
{
    GameDataCourse* courses = mCourses;
    if ((u32)mCourseNum > (u32)courseIndex) courses = &courses[courseIndex];
    return courses->mFlags->isOn("\203\213\203\103\201\133\203\127\203\116\203\212\203\101" /* ルイージクリア */);
}

void rp::stopGhostPlayerByGoal(s32 delay)
{
    if (al::isExistSceneObj(cSceneObjId_GhostPlayerRecorder)) {
        al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_GhostPlayerRecorder);
        if (iSceneObj) ((GhostPlayerRecorder*)iSceneObj)->stopGhostPlayer(delay, true);
    }
}

// Takes the propeller block or the coin block off the player's head.
bool rp::tryRemovePlayerBlock(al::HitSensor* playerSensor, bool isAtGoal, bool isBlowLow)
{
    s32 kind = 0;
    if (!((PlayerActor*)playerSensor->mParentActor)->mParts->mWearBox->isWearKind(kind)) {
        kind = 1;
        if (!((PlayerActor*)playerSensor->mParentActor)->mParts->mWearBox->isWearKind(kind)) return false;
    }
    ((PlayerActor*)playerSensor->mParentActor)->mModelHolder->showShadow();
    ((PlayerActor*)playerSensor->mParentActor)->mParts->mWearBox->remove(kind, isAtGoal, isBlowLow);
    return true;
}

void func_002F8AAC(Peach* a0)
{
    a0->mIsRescueEnabled = true;
}

bool PoleGoal::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    sead::Vector3f vector2;
    sead::Vector3f boundDir;
    sead::Vector3f puppetTrans;
    sead::Vector3f poleDir;
    sead::Vector3f vector;
    bool v4;
    f32 y;
    f32 z;
    if (!al::isMsg62(msg)) {
        if (al::isSensorName(self, "Body")) {
            poleDir = *&sead::Vector3f::ey;
            if (al::isHitCylinderSensor(other, self, poleDir, 10.0f)) {
                if (al::isMsgPlayerFireBallAttack(msg) && mFireBallInterval >= 5) {
                    vector2.setSub(other->mPosition, al::getTrans(this));
                    f32 z2 = vector2.z;
                    boundDir.x = vector2.x;
                    boundDir.z = z2;
                    boundDir.y = 0.0f;
                    al::normalizeOrZero(&boundDir);
                    rp::boundFireBall(other, other->mPosition, boundDir);
                    v4 = false;
                    mFireBallInterval = v4;
                    return v4;
                }
                if (al::isMsgPlayerBoomerangReflect(msg)) {
                    al::startHitReaction(other->mParentActor, "HitBoomerangReflect", &other->mPosition);
                    return true;
                }
            }
        }
        if (rp::isMsgBindStart(msg) && al::isNerve(this, &sPoleGoalNrvWait)) return true;
        v4 = rp::isMsgBindInit(msg);
        if (v4) {
            mIsCaught = true;
            al::invalidateClipping(this);
            rp::invalidateStageOperation();
            mPlayerSensor = other;
            sead::Vector3f* vector3f = rp::getPlayerVelocity();
            mPlayerVelocity.x = vector3f->x;
            mPlayerVelocity.y = vector3f->y;
            mPlayerVelocity.z = vector3f->z;
            PlayerBindPuppet* playerBindPuppet = rp::startPlayerPuppet(self, other);
            mPlayerPuppet = playerBindPuppet;
            vector.setAdd(rp::getPuppetTrans(playerBindPuppet), mPlayerVelocity);
            y = vector.y;
            z = vector.z;
            puppetTrans.x = vector.x;
            puppetTrans.y = y;
            puppetTrans.z = z;
            rp::setPuppetTrans(mPlayerPuppet, puppetTrans);
            al::setNerve(this, &sPoleGoalNrvCatch);
            return true;
        }
        return v4;
    }
    return true;
}

void PoleGoalNrvFall::execute(al::NerveKeeper* a1)
{
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    sead::Vector3f poleTrans;
    sead::Vector3f puppetTrans;
    f32 z;
    PoleGoal* host = (PoleGoal*)a1->mHost;
    if (al::isFirstStep(host)) {
        rp::startPuppetAction(host->mPlayerPuppet, sead::SafeString("GoalPoleFall"));
        host->mMarioFlag->startUp();
    }
    sead::Vector3f* vector3f = &al::getTrans(host);
    f32 x13 = vector3f->x;
    f32 y = vector3f->y;
    s32 isBottom = 0;
    poleTrans.z = vector3f->z;
    poleTrans.x = x13;
    poleTrans.y = y;
    f32 minHeight = y + 90.0f;
    f32 newHeight = host->mGrabHeight - 20.0f;
    host->mGrabHeight = newHeight;
    if (newHeight < minHeight) host->mGrabHeight = minHeight;
    f32 grabHeight = host->mGrabHeight;
    f32 y2 = poleTrans.y;
    if (newHeight < minHeight) isBottom = 1;
    vector2.setMul(sead::Vector3f::ey, grabHeight - y2);
    f32 y3 = vector2.y;
    z = vector2.z;
    vector.x = vector2.x;
    vector.y = y3;
    vector.z = z;
    vector3.setAdd(poleTrans, vector);
    f32 y4 = vector3.y;
    f32 z2 = vector3.z;
    puppetTrans.x = vector3.x;
    puppetTrans.y = y4;
    puppetTrans.z = z2;
    rp::setPuppetTrans(host->mPlayerPuppet, puppetTrans);
    if (isBottom != 0) al::setNerve(host, &sPoleGoalNrvFallEnd);
}

void PoleGoal::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (!al::isSensorEnemy(self)) return;
    rp::sendMsgGoalKill(other, self);
}

void PoleGoalNrvPoleWait::execute(al::NerveKeeper* a1)
{
    ((PoleGoal*)a1->mHost)->exePoleWait();
}

void PoleGoalNrvCatch::execute(al::NerveKeeper* a1)
{
    s32 b80[21];
    s32 y;
    f32 x29;
    f32 z;
    PoleGoal* host = (PoleGoal*)a1->mHost;
    if (al::isFirstStep(host)) {
        sead::Vector3f* vector3f = &al::getTrans(host);
        s32 x5 = bits(vector3f->x);
        y = bits(vector3f->y);
        field<s32>(b80, 0x3C) = bits(vector3f->z);
        field<s32>(b80, 0x34) = x5;
        field<s32>(b80, 0x38) = y;
        sead::Vector3f* vector3f2 = &rp::getPuppetTrans(host->mPlayerPuppet);
        f32 x10 = field<f32>(b80, 0x38);
        f32 y2 = vector3f2->y;
        f32 lowestY = x10 + 90.0f;
        f32 highestY = x10 + 800.0f - 50.0f;
        if (y2 < lowestY) {
            y2 = lowestY;
        } else if (y2 > highestY) {
            y2 = highestY;
        }
        field<f32>(b80, 0x38) = y2;
        sead::Vector3f* vector3f3 = &rp::getPuppetTrans(host->mPlayerPuppet);
        if (!(vector3f3->y > field<f32>(b80, 0x38))) {
            f32 x17 = host->mPlayerVelocity.x;
            z = host->mPlayerVelocity.z;
            ((sead::Vector3f*)((s32)b80 + 0x28))->setSub(rp::getPuppetTrans(host->mPlayerPuppet), *(sead::Vector3f*)((s32)b80 + 0x34));
            f32 x26 = field<f32>(b80, 0x28);
            f32 x27 = field<f32>(b80, 0x2C);
            f32 x28 = field<f32>(b80, 0x30);
            x29 = flt(toInt(__builtin_sqrtf(x26 * x26 + x27 * x27 + x28 * x28) / __builtin_sqrtf(x17 * x17 + z * z)));
            (f32&)host->mBindMoveTime = x29;
        } else {
            sead::Vector3f* vector3f4 = &rp::getPuppetTrans(host->mPlayerPuppet);
            if (vector3f4->y - field<f32>(b80, 0x38) > 100.0f) host->mIsTop = true;
            f32 x34 = host->mPlayerVelocity.x;
            f32 y3 = host->mPlayerVelocity.y;
            f32 z2 = host->mPlayerVelocity.z;
            ((sead::Vector3f*)((s32)b80 + 0x28))->setSub(rp::getPuppetTrans(host->mPlayerPuppet), *(sead::Vector3f*)((s32)b80 + 0x34));
            f32 x43 = field<f32>(b80, 0x28);
            f32 x44 = field<f32>(b80, 0x2C);
            f32 x45 = field<f32>(b80, 0x30);
            x29 = flt(toInt(__builtin_sqrtf(x43 * x43 + x44 * x44 + x45 * x45) / __builtin_sqrtf(x34 * x34 + y3 * y3 + z2 * z2)));
            (f32&)host->mBindMoveTime = x29;
        }
        s32 moveTime = bits(x29);
        if (moveTime > 8) {
            host->mBindMoveTime = 8;
        } else if (moveTime <= 0) {
            host->mBindMoveTime = 1;
        }
        ((sead::Vector3f*)((s32)b80 + 0x28))->setSub(*(sead::Vector3f*)((s32)b80 + 0x34), rp::getPuppetTrans(host->mPlayerPuppet));
        copy<3>((void*)((s32)b80 + 4), (void*)((s32)b80 + 0x28));
        ((sead::Vector3f*)((s32)b80 + 0x28))->setDiv(*(sead::Vector3f*)((s32)b80 + 4), (f32)host->mBindMoveTime);
        copy<3>(&host->mBindMoveStep, (void*)((s32)b80 + 0x28));
        sead::Vector3f* vector3f5 = &al::getTrans(host);
        ((sead::Vector3f*)((s32)b80 + 0x28))->setSub(*vector3f5, rp::getPuppetTrans(host->mPlayerPuppet));
        s32 v10 = field<s32>(b80, 0x30);
        field<s32>(b80, 0x1C) = field<s32>(b80, 0x28);
        field<s32>(b80, 0x24) = v10;
        field<f32>(b80, 0x20) = 0.0f;
        al::normalize((sead::Vector3f*)((s32)b80 + 0x1C));
        al::calcUpDir((sead::Vector3f*)((s32)b80 + 0x44), host);
        al::makeQuatUpFront(&host->mPlayerQuat, *(sead::Vector3f*)((s32)b80 + 0x44), *(sead::Vector3f*)((s32)b80 + 0x1C));
        rp::setPuppetQuat(host->mPlayerPuppet, host->mPlayerQuat);
    }
    ((sead::Vector3f*)b80)->setAdd(rp::getPuppetTrans(host->mPlayerPuppet), host->mBindMoveStep);
    copy<3>((void*)((s32)b80 + 16), b80);
    f32 x89 = host->mPlayerVelocity.y - 3.8f;
    host->mPlayerVelocity.y = x89;
    field<f32>(b80, 0x14) += x89;
    sead::Vector3f* vector3f6 = &al::getTrans(host);
    if (vector3f6->y + 100.0f > field<f32>(b80, 0x14)) {
        sead::Vector3f* vector3f7 = &al::getTrans(host);
        field<f32>(b80, 0x14) = vector3f7->y + 100.0f;
    }
    rp::setPuppetTrans(host->mPlayerPuppet, *(sead::Vector3f*)((s32)b80 + 16));
    if (host->mIsTop) {
        sead::Vector3f* vector3f8 = &al::getTrans(host);
        if (vector3f8->y + 660.0f > field<f32>(b80, 0x14)) {
            sead::Vector3f* vector3f9 = &al::getTrans(host);
            field<f32>(b80, 0x14) = vector3f9->y + 660.0f;
        }
        rp::setPuppetTrans(host->mPlayerPuppet, *(sead::Vector3f*)((s32)b80 + 16));
    }
    Peach* type = (Peach*)al::isGreaterEqualStep(host, host->mBindMoveTime - 3);
    if (type) {
        stopBgm(5);
        al::stopAllBgm(3);
        al::setSoundEnvironment("\203\121\201\133\203\200\203\116\203\212\203\101" /* ゲームクリア */, 0xA);
        sead::Vector3f* vector3f10 = &al::getTrans(host);
        f32 poleY = vector3f10->y;
        rp::setPuppetVelocity(host->mPlayerPuppet, sead::Vector3f::zero);
        sead::Vector3f* vector3f11 = &rp::getPuppetTrans(host->mPlayerPuppet);
        f32 minY = poleY + 90.0f;
        f32 y5 = vector3f11->y;
        f32 maxY = poleY + 800.0f - 50.0f;
        if (y5 < minY) {
            y5 = minY;
        } else if (y5 > maxY) {
            y5 = maxY;
        }
        host->mGrabHeight = y5;
        bool isFlagUp = host->mIsFlagUp;
        if (!(y5 > poleY + 350.0f)) {
            if (!isFlagUp) {
                al::tryStartAction(host, "GoalLowWithKoopaFlag");
            } else {
                al::tryStartAction(host, "GoalLowNoKoopaFlag");
            }
        } else if (!isFlagUp) {
            al::tryStartAction(host, "GoalHighWithKoopaFlag");
        } else {
            al::tryStartAction(host, "GoalHighNoKoopaFlag");
        }
        if (!(host->mGrabHeight > poleY + 650.0f)) {
            rp::startPuppetSe(host->mPlayerPuppet, "SePvCatchPole");
            rp::startPuppetSe(host->mPlayerPuppet, "SePmGrabPole");
            rp::startPuppetAction(host->mPlayerPuppet, sead::SafeString("GoalPoleWait"));
            sead::Vector3f* vector3f12 = &al::getTrans(host);
            s32 v44 = toInt((host->mGrabHeight - vector3f12->y - 90.0f) * 0.001754386f * 100.0f);
            if (rp::getGoalHeightRate() < v44) rp::setGoalHeightRate(v44);
            al::setNerve(host, &sPoleGoalNrvPoleWait);
        } else {
            sead::Vector3f* vector3f13 = &al::getTrans(host);
            s32 x156 = bits(vector3f13->x);
            s32 y6 = bits(vector3f13->y);
            field<s32>(b80, 0x24) = bits(vector3f13->z);
            field<s32>(b80, 0x1C) = x156;
            field<s32>(b80, 0x20) = y6;
            f32 x157 = flt(y6) + 660.0f;
            field<f32>(b80, 0x20) = x157;
            host->mGrabHeight = x157;
            rp::setPuppetTrans(host->mPlayerPuppet, *(sead::Vector3f*)((s32)b80 + 0x1C));
            rp::startPuppetAction(host->mPlayerPuppet, sead::SafeString("GoalPoleTop"));
            rp::setGoalHeightRate(0x64);
            host->mIsTop = true;
            al::setNerve(host, &sPoleGoalNrvTop);
        }
        rp::tryRemovePlayerBlock(host->mPlayerSensor, true, true);
        rp::stopGhostPlayerByGoal(0);
        if (host->mIsFlagUp) host->mMarioFlag->disappear();
        al::validateHitSensor(host, "GoalKill");
        type = (Peach*)host->mType;
        if ((u32)(s32)type == (u32)2) {
            type = host->mPeach;
            func_002F8AAC(type);
        }
    }
}

void PoleGoal::init(const al::ActorInitInfo& info)
{
    sead::Vector3f vector;
    const char* objectName;
    sead::Vector3f flagPos;
    sead::Vector3f polePos;
    s32 bgmType;
    f32 killRadius;
    f32 y;
    bgmType = -1;
    al::tryGetArg0(&bgmType, info);
    if (bgmType == 0) mIsBgmSMB = true;
    al::tryGetObjectName(&objectName, info);
    if (!al::isEqualString(objectName, "PoleGoal")) {
        if (!al::isEqualString(objectName, "PoleGoalSuper")) {
            if (al::isEqualString(objectName, "PoleGoalLast")) {
                mType = cPoleGoalType_Last;
                al::initActorWithArchiveName(this, info, "PoleGoalLast", NULL);
                Peach* peach_ = new Peach("\203\163\201\133\203\140\225\120" /* ピーチ姫 */);
                mPeach = peach_;
                vcall<void>(peach_, 0x4, (s32)&info);
            }
        } else {
            mType = cPoleGoalType_Super;
            al::initActorWithArchiveName(this, info, "PoleGoalSuper", NULL);
        }
    } else {
        mType = cPoleGoalType_Normal;
        al::initActorWithArchiveName(this, info, "PoleGoal", NULL);
    }
    mBall = new al::LiveActor("PoleGoalBall");
    al::initActorWithArchiveAndSuffix(mBall, info, "PoleGoalBall", NULL);
    al::LiveActor* ball = mBall;
    ball->makeActorAppeared();
    al::calcJointPos(&flagPos, this, "Flag1");
    al::calcJointPos(&polePos, this, "Pole");
    vector.setSub(flagPos, polePos);
    f32 x49 = vector.x;
    mFlagOffset.z = vector.z;
    mFlagOffset.x = x49;
    mFlagOffset.y = 0.0f;
    al::tryGetArg1(&mIsGoalPoseLv3, info);
    sead::Vector3f* vector3f = &al::getTrans(this);
    f32 x50 = vector3f->x;
    y = vector3f->y;
    mBindPos.z = vector3f->z;
    mBindPos.x = x50;
    mBindPos.y = y;
    al::setHitSensorPosPtr(this, "Bind", &mBindPos);
    al::invalidateHitSensor(this, "GoalKill");
    killRadius = -1.0f;
    al::tryGetArg2(&killRadius, info);
    f32 killRadius2 = killRadius;
    if (killRadius2 > 0.0f) al::setSensorRadius(this, "GoalKill", killRadius2);
    al::CameraTicket* cameraTicket = al::initAnimCamera(this, "DemoPoleGoal", -1, 200.0f, 0.4f);
    PoleGoalType type = mType;
    mDemoCamera = cameraTicket;
    if (type == cPoleGoalType_Normal || type == cPoleGoalType_Super) {
        mJumpCamera = al::initAnimCamera(this, "DemoPoleGoalJump", -1, 200.0f, 0.4f);
    } else if (type == cPoleGoalType_Last) {
        mJumpCamera = al::initAnimCamera(this, "DemoPoleGoalLast", -1, 200.0f, 0.4f);
    }
    mCoinCharger = new CoinCharger(*info.mLayoutInitInfo);
    MarioFlag* marioFlag_ = new MarioFlag("\203\175\203\212\203\111\203\164\203\211\203\142\203\117" /* マリオフラッグ */);
    mMarioFlag = marioFlag_;
    vcall<void>(marioFlag_, 0x4, (s32)&info);
    bool isCleared = rp::isCurrentCourseCleared();
    mIsFlagUp = isCleared;
    if (isCleared) {
        sead::Vector3f* vector3f2 = &al::getTrans(this);
        mMarioFlag->appearCleared(*vector3f2);
    }
    al::initNerve(this, &sPoleGoalNrvWait, 0);
    makeActorAppeared();
}

void PoleGoal::control()
{
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f poleTrans;
    sead::Vector3f topTrans;
    sead::Vector3f segmentStart;
    sead::Vector3f segmentEnd;
    sead::Vector3f vector;
    f32 z;
    sead::Vector3f* vector3f = &al::getTrans(this);
    f32 x = vector3f->x;
    f32 y = vector3f->y;
    poleTrans.z = vector3f->z;
    poleTrans.x = x;
    poleTrans.y = y;
    z = poleTrans.z;
    topTrans.x = x;
    topTrans.y = y;
    topTrans.z = z;
    topTrans.y = y + 800.0f;
    vector.setMul(sead::Vector3f::ey, 10.0f);
    vector2 = vector;
    vector4.setSub(topTrans, vector2);
    segmentEnd = vector4;
    vector5.setMul(sead::Vector3f::ey, 100.0f);
    vector3 = vector5;
    vector6.setAdd(poleTrans, vector3);
    segmentStart = vector6;
    al::calcClosestSegmentPoint(&mBindPos, rp::getPlayerPos(), segmentStart, segmentEnd);
    sead::Vector3f* vector3f2 = &rp::getPlayerPos();
    al::setSensorRadius(this, "Bind", 65.0f + (vector3f2->y - poleTrans.y) * 65.0f * 0.00125f);
    s32 fireBallInterval = mFireBallInterval;
    if (fireBallInterval < 5) mFireBallInterval = fireBallInterval + 1;
}

void PoleGoal::calcAnim()
{
    sead::Vector3f vector10;
    sead::Vector3f vector9;
    sead::Vector3f vector8;
    sead::Vector3f vector7;
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f ballOffset;
    sead::Vector3f vector3;
    sead::Vector3f polePos;
    sead::Vector3f flagPos;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    sead::Vector3f ballTrans;
    sead::Vector3f puppetTrans;
    f32 y;
    al::LiveActor::calcAnim();
    if ((al::isNerve(this, &sPoleGoalNrvTop) || al::isNerve(this, &sPoleGoalNrvPoleWait)) && (al::isSklAnimPlaying(this, "GoalLow", 0) || al::isSklAnimPlaying(this, "GoalHigh", 0))) {
        al::calcJointPos(&flagPos, this, "Flag1");
        al::calcJointPos(&polePos, this, "Pole");
        vector.setSub(flagPos, polePos);
        vector2 = vector;
        vector5.setMul(vector2, mGrabHeight - polePos.y);
        vector4 = vector5;
        vector7.setDiv(vector4, flagPos.y - polePos.y);
        vector3 = vector7;
        vector8.setAdd(polePos, vector3);
        puppetTrans = vector8;
        rp::setPuppetTrans(mPlayerPuppet, puppetTrans);
        vector9.setSub(flagPos, polePos);
        vector6 = vector9;
        vector10.setSub(vector6, mFlagOffset);
        y = vector10.y;
        f32 z = vector10.z;
        ballOffset.x = vector10.x;
        ballOffset.y = y;
        ballOffset.z = z;
        ballOffset.setMul(ballOffset, 800.0f / y);
        ballOffset.y = 0.0f;
        sead::Vector3f* vector3f = &al::getTrans(this);
        f32 x58 = vector3f->x;
        f32 y2 = vector3f->y;
        ballTrans.z = vector3f->z;
        ballTrans.x = x58;
        ballTrans.y = y2;
        ballTrans.setAdd(ballTrans, ballOffset);
        al::setTrans(mBall, ballTrans);
    }
}

PoleGoal::PoleGoal(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mType = cPoleGoalType_Normal;
    mPlayerPuppet = NULL;
    mBindPos = *&sead::Vector3f::zero;
    mBindMoveStep = *&sead::Vector3f::zero;
    f32 x5 = sead::Vector3f::zero.x;
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mBindMoveTime = 0;
    mFallWaitTime = 0x1E;
    mPlayerVelocity.x = x5;
    mPlayerVelocity.y = y;
    mPlayerVelocity.z = z;
    mGrabHeight = 0.0f;
    f32 x7 = sead::Quatf::unit.x;
    f32 s_00430504 = flt((s32)data_00430504);
    f32 x6 = data_00430508;
    mPlayerQuat.w = flt((s32)data_0043050C);
    mPlayerQuat.x = x7;
    mPlayerQuat.y = s_00430504;
    mPlayerQuat.z = x6;
    f32 y2 = sead::Vector3f::zero.y;
    f32 z2 = sead::Vector3f::zero.z;
    mJumpStartTrans.x = sead::Vector3f::zero.x;
    mJumpStartTrans.y = y2;
    mJumpStartTrans.z = z2;
    mIsCaught = false;
    mIsShowClear = false;
    mIsDemoEnd = false;
    mDemoCamera = NULL;
    mJumpCamera = NULL;
    mCoinCharger = NULL;
    mMarioFlag = NULL;
    mIsBgmSMB = false;
    mIsTop = false;
    mPeach = NULL;
    mIsFlagUp = false;
    mFireBallInterval = 0;
    mIsGoalPoseLv3 = false;
    mBall = NULL;
    f32 x8 = sead::Vector3f::zero.x;
    f32 y3 = sead::Vector3f::zero.y;
    f32 z3 = sead::Vector3f::zero.z;
    mPlayerSensor = NULL;
    mFlagOffset.z = z3;
    mFlagOffset.x = x8;
    mFlagOffset.y = y3;
}

// The course was cleared before: the flag hangs as high as the player got.
void MarioFlag::appearCleared(const sead::Vector3f& poleTrans)
{
    sead::Vector3f flagTrans;
    f32 height;
    f32 rate = (f32)rp::getGoalHeightRate() * 0.01f;
    if (!mIsSuper) {
        height = al::lerpValue(rate, 150.0f, 690.0f);
    } else {
        height = al::lerpValue(rate, 230.0f, 620.0f);
    }
    al::tryStartAction(this, "Wait");
    const char* animName = rp::getGoalFlagAnimName();
    if (!animName) animName = "Mario";
    al::startMtpAnim(this, animName);
    f32 y = poleTrans.y;
    f32 z = poleTrans.z;
    flagTrans.x = poleTrans.x;
    flagTrans.y = y;
    flagTrans.z = z;
    flagTrans.y = y + height;
    al::setTrans(this, flagTrans);
    makeActorAppeared();
}

void MarioFlag::stop(bool isGolden)
{
    sead::Vector3f flagTrans;
    al::setVelocityZero(this);
    if (!isGolden) {
        al::tryStartAction(this, "StopNormal");
    } else {
        f32 y = mPoleTrans.y;
        f32 z = mPoleTrans.z;
        flagTrans.x = mPoleTrans.x;
        flagTrans.y = y;
        flagTrans.z = z;
        flagTrans.y = y + mMaxHeight;
        al::setTrans(this, flagTrans);
        if (!rp::isPlayerLuigi()) {
            al::tryStartAction(this, "StopGoldenMario");
        } else {
            al::tryStartAction(this, "StopGoldenLuigi");
        }
    }
    al::setNerve(this, &sMarioFlagNrvStop);
}

void MarioFlag::startUp()
{
    al::setNerve(this, &sMarioFlagNrvUp);
}

void MarioFlag::disappear()
{
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f sideDir;
    sead::Vector3f vector;
    al::tryStartAction(this, "Disappear");
    sead::Vector3f* vector3f = &al::getTrans(this);
    mEffectTrans.x = vector3f->x;
    mEffectTrans.y = vector3f->y;
    mEffectTrans.z = vector3f->z;
    al::calcSideDirByQuat(&sideDir, this);
    if (!mIsSuper) {
        vector.setMul(sideDir, 80.0f);
        vector2 = vector;
        mEffectTrans.setAdd(mEffectTrans, vector2);
    } else {
        vector3.setMul(sideDir, 120.0f);
        vector4 = vector3;
        mEffectTrans.setAdd(mEffectTrans, vector4);
    }
    al::emitEffect(&((al::IUseEffectKeeper&)*this), "Disappear", &mEffectTrans);
}

void PoleGoalNrvWait::execute(al::NerveKeeper* a1)
{
    PoleGoal* host = (PoleGoal*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    if (host->mIsFlagUp) {
        al::startMtpAnim(host, "Disappear");
        return;
    }
    al::startMtpAnim(host, "KoopaFlag");
    al::startSklAnim(host, "BeforeWait", 0);
}

void PoleGoalNrvTop::execute(al::NerveKeeper* a1)
{
    sead::Vector3f offset;
    sead::Vector3f oneUpPos;
    PoleGoal* host = (PoleGoal*)a1->mHost;
    if (al::isFirstStep(host)) {
        host->mIsTop = true;
        sead::Vector3f* vector3f = &rp::getPlayerTrans();
        offset.x = 0.0f;
        offset.y = 100.0f;
        offset.z = 0.0f;
        oneUpPos.setAdd(*vector3f, offset);
        rp::getOneUp(oneUpPos.x, oneUpPos.y, oneUpPos.z);
    }
    if (rp::isPuppetActionEnd(host->mPlayerPuppet)) {
        rp::startPuppetAction(host->mPlayerPuppet, sead::SafeString("GoalPoleWait"));
        al::setNerve(host, &sPoleGoalNrvPoleWait);
        host->mFallWaitTime = 0x14;
    }
}

void PoleGoalNrvFallEnd::execute(al::NerveKeeper* a1)
{
    PoleGoal* host = (PoleGoal*)a1->mHost;
    if (al::isFirstStep(host)) {
        rp::startPuppetAction(host->mPlayerPuppet, sead::SafeString("GoalPoleFallEnd"));
        host->mMarioFlag->stop(host->mIsTop);
    }
    if (host->mType == cPoleGoalType_Last) {
        if (al::isStep(host, 0x12)) goto L19;
    } else if (rp::isPuppetActionEnd(host->mPlayerPuppet)) {
        goto L19;
    }
    if (host->mType == cPoleGoalType_Last && al::isStep(host, 0)) startBgm("\203\116\203\212\203\101\201\133\203\211\203\130\203\147" /* クリアーラスト */);
    return;
L19:;
    al::setNerve(host, &sPoleGoalNrvTurn);
}
