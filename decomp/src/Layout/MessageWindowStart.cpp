#include "Layout/MessageWindowStart.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Camera/SceneCameraUtil.hpp"
#include "Layout/CommonLayoutHolder.hpp"
#include "Layout/CourseList.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Layout/WindowMessage.hpp"
#include "Layout/WipeHolderCloseEndSoftReset.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorHitReactionStart.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/ActorVelocityScale.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/ParallelDirection.hpp"
#include "Library/Nerve/CourseSelectPlayerNrvRunToWorld.hpp"
#include "Library/Nerve/CourseSelectPlayerNrvRunToWorldEnd.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/WildcardMatch.hpp"
#include "Library/Sound/SeDirector.hpp"
#include "Library/Sound/SeDirectorGet.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/NoteObj.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerHolder.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Raw.hpp"
#include "Save/GameDataFileRead.hpp"
#include "Scene/CourseSelectPlayer.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Sequence/ProductStageStartParam.hpp"
#include "Sequence/ProductStateStageSceneInit.hpp"
#include "Sound/SeVolumeDirector.hpp"
#include "Stage/CourseType.hpp"
#include "System/Application.hpp"
#include "Types.hpp"

bool sead::isMatchPattern(const char* text, const char**pattern)
{
    s32 textEnd[2];
    field<s32>(textEnd, 0x0) = 0;
    const char* patternEnd = sead::matchPattern((const char**)textEnd, text, pattern, NULL, NULL);
    return field<u8>(field<s32>(textEnd, 0x0), 0x0) == 0 && patternEnd && *patternEnd == 0 ? 1 : 0;
}

PlayerPuppet* PlayerHolder::tryStartPuppet()
{
    if (!mIsPuppetActive) {
        PlayerHolderEntry* entry = mEntry;
        if (entry && ((PlayerPuppet*)entry)->start()) {
            PlayerHolderEntry* entry2 = mEntry;
            mIsPuppetActive = true;
            return (PlayerPuppet*)entry2;
        }
    }
    return NULL;
}

void al::startSeVolume(const char* presetName, s32 frames)
{
    al::SeDirector* seDirector = al::getSeDirector();
    ((SeVolumeModifierHolder*)field<s32>(seDirector, 0x10))->changePreset(1, presetName, frames);
}

bool rp::isMessageWindowAlive()
{
    CommonLayoutHolder* commonLayoutHolder = rp::getCommonLayoutHolder();
    WindowMessage* messageWindow = commonLayoutHolder->mMessageWindow;
    if (messageWindow) {
        CommonLayoutHolder* commonLayoutHolder2 = rp::getCommonLayoutHolder();
        messageWindow = (WindowMessage*)commonLayoutHolder2->mMessageWindow->mIsAlive;
    }
    return (s32)messageWindow;
}

void rp::startMessageWindow(const char* fileName, const char* label, bool isWait)
{
    CommonLayoutHolder* commonLayoutHolder = rp::getCommonLayoutHolder();
    WindowMessage* messageWindow = commonLayoutHolder->mMessageWindow;
    messageWindow->startMessage(fileName, label, isWait);
    al::startSeByName(messageWindow ? &((al::IUseAudioKeeper&)*messageWindow) : NULL, "SeSyConfirmWndAppearFirst");
}

bool al::turnQuatVecToVec(sead::Quatf* out, const sead::Quatf& quat, const sead::Vector3f& from, const sead::Vector3f& to, f32 radian)
{
    sead::Vector3f toDir;
    sead::Vector3f fromDir;
    sead::Quatf rotation;
    toDir = to;
    if (from.x * to.x + from.y * to.y + from.z * to.z >= 0.0f || !al::isParallelDirection(from, to, 0.01f)) {
        fromDir = from;
    } else {
        al::turnRandomVector(&fromDir, from, 0.001f);
    }
    al::normalizeOrZero(&fromDir);
    al::normalizeOrZero(&toDir);
    al::makeQuatRotationLimit(&rotation, fromDir, toDir, radian);
    multiplyQuat(out, &rotation, (sead::Quatf*)&quat);
    sead::normalizeQuat(out);
    return fromDir.x * toDir.x + fromDir.y * toDir.y + fromDir.z * toDir.z > 0.995f ? 1 : 0;
}

void rp::updateItemMoveVelocity(al::LiveActor* actor, f32 accel, f32 gravity, f32 groundFriction, f32 airFrictionH, f32 airFrictionV)
{
    sead::Vector3f frontDir;
    sead::Vector3f vector;
    sead::Vector3f accelVec;
    if (!al::isOnGround(actor, 0)) {
        al::addVelocityToGravity(actor, gravity);
        al::scaleVelocityHV(actor, airFrictionH, airFrictionV);
        return;
    }
    sead::Vector3f* velocity = &al::getVelocity(actor);
    al::verticalizeVec(&frontDir, al::getGravity(actor), *velocity);
    if (al::normalizeOrZero(&frontDir)) al::calcFrontDir(&frontDir, actor);
    accelVec.setMul(frontDir, accel);
    vector = accelVec;
    al::addVelocity(actor, vector);
    al::scaleVelocity(actor, groundFriction);
}

void al::scaleVelocityHV(al::LiveActor* actor, f32 scaleH, f32 scaleV)
{
    al::ActorPoseKeeperBase* poseKeeper = actor->mPoseKeeper;
    s32 velocity = vcall<s32>(poseKeeper, 0x20);
    field<f32>(velocity, 0x0) *= scaleH;
    field<f32>(velocity, 0x4) *= scaleV;
    field<f32>(velocity, 0x8) *= scaleH;
}

s32 rp::getCameraIdArg(const al::ActorInitInfo& info)
{
    s32 cameraId;
    s32 result;
    cameraId = -1;
    if (info.mPlacementInfo->tryGetIntByKey(&cameraId, "CameraId")) {
        result = cameraId;
    } else {
        result = -1;
    }
    return result;
}

void ProductStageStartParam::setCourse(s32 serialIndex)
{
    s32 worldIndex;
    s32 courseIndex[2];
    worldIndex = 0;
    field<s32>(courseIndex, 0x0) = 0;
    if (rp::getCourseList()->findWorldAndCourse(&worldIndex, (s32*)courseIndex, serialIndex)) {
        mWorldIndex = worldIndex;
        mCourseIndex = field<s32>(courseIndex, 0x0);
        mScenario = rp::getCourseList()->getScenario(mWorldIndex, mCourseIndex);
    }
}

bool CourseId::isDokan()
{
    s32 isDokanCourse;
    if (getCourseType() == cCourseType_Dokan) {
        isDokanCourse = 1;
    } else {
        isDokanCourse = 0;
    }
    return isDokanCourse;
}

bool CourseSelectPlayer::isRunToWorld()
{
    bool isRun;
    if (!al::isNerve((al::LiveActor*)this, &sCourseSelectPlayerNrvRunToWorld)) {
        isRun = al::isNerve((al::LiveActor*)this, &sCourseSelectPlayerNrvRunToWorldEnd);
        if (!isRun) return isRun;
    }
    isRun = true;
    return isRun;
}

bool WipeHolder::isAnyActive()
{
    bool isWipeActive;
    if (!mFadeBlack->isActive() && !mFadeWhite->isActive() && !mWipeRing->isActive() && !mWipeKinopio->isActive() && !mWipeBox->isActive() && !mWipeSpecialDokan->isActive()) {
        isWipeActive = mWipeCurtain->isActive();
        if (!isWipeActive) return isWipeActive;
    }
    isWipeActive = true;
    return isWipeActive;
}
