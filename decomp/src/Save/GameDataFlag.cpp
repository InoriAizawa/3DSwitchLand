#include "Save/GameDataFlag.hpp"

#include "Demo/DemoBase.hpp"
#include "Demo/DemoSceneObjHolderCut.hpp"
#include "Layout/FileInfo.hpp"
#include "Layout/PhotoLayout.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Controller/PadShaken.hpp"
#include "Library/Controller/PadTriggerDirection.hpp"
#include "Library/Input/PadTriggerTouch.hpp"
#include "Library/Layout/SimpleLayoutAppearWaitEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/ProductStateStageNrvDestroy.hpp"
#include "Library/Nerve/al__SimpleLayoutAppearWaitEndNrvWait.hpp"
#include "Library/Nw/BasicSoundPlayer.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Raw.hpp"
#include "Save/GameDataCourseCtor.hpp"
#include "Save/GameDataFileReset.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Save/WorldOpen.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Scene/SceneUtil.hpp"
#include "Sequence/PlaySessionAddCoin.hpp"
#include "Stage/CourseType.hpp"
#include "System/GameSystem.hpp"
#include "System/RootTask.hpp"
#include "Types.hpp"

void rp::onGameDataFlag(const char* name)
{
    getGameDataHolder()->getCurrentFile()->onFlag(name);
}

void GameDataFile::onFlag(const char* name)
{
    mFlags->on(name);
}

bool isGameDataFlagOn(const char* name)
{
    return getGameDataHolder()->getCurrentFile()->isFlagOn(name);
}

bool GameDataFile::isFlagOn(const char* name)
{
    return mFlags->isOn(name);
}

GameDataFile* rp::getGameDataFile(s32 fileIndex)
{
    return getGameDataHolder()->getFile(fileIndex);
}

GameDataFile* GameDataHolder::getFile(s32 index)
{
    return &mFiles[index];
}

s32 rp::getCurrentBestTime(s32 courseIndex)
{
    return getGameDataHolder()->getCurrentFile()->getBestTime(courseIndex);
}

s32 GameDataFile::getBestTime(s32 courseIndex)
{
    s32 bestTime;
    if ((isMiiFilled(mMii) ^ 1) != 0) {
        bestTime = 0;
    } else {
        GameDataCourse* courses = mCourses;
        if ((u32)mCourseNum > (u32)courseIndex) courses = &courses[courseIndex];
        bestTime = courses->mBestTime;
    }
    return bestTime;
}

bool GameDataFile::isCourseFlagOn(s32 courseIndex, const char* name)
{
    GameDataCourse* courses = mCourses;
    if ((u32)mCourseNum > (u32)courseIndex) courses = &courses[courseIndex];
    return courses->mFlags->isOn(name);
}

bool CourseId::isEmpty()
{
    s32 isEmptyCourse;
    if (getCourseType() == cCourseType_Empty) {
        isEmptyCourse = 1;
    } else {
        isEmptyCourse = 0;
    }
    return isEmptyCourse;
}

GameDataFile* GameDataHolder::getCurrentFile()
{
    s32 fileIndex = mFileIndex;
    return &mFiles[fileIndex];
}

PlaySession* getPlaySession()
{
    RootTask* rootTask = al::getApplication()->getRootTask();
    return rootTask->mGameSystem->mPlaySession;
}

bool rp::isPadTriggerDecide(s32 port)
{
    bool isTrigger;
    if (!al::isPadTriggerA(port) && !al::isPadTriggerB(port) && !al::isPadTriggerX(port) && !al::isPadTriggerY(port)) {
        isTrigger = al::isPadTriggerTouch(port);
        if (!isTrigger) return isTrigger;
    }
    isTrigger = true;
    return isTrigger;
}

bool al::SimpleLayoutAppearWaitEnd::isWait()
{
    return al::isNerve((al::LiveActor*)this, &sSimpleLayoutAppearWaitEndNrvWait);
}

bool DemoBase::tryShakePhoto()
{
    PhotoLayout* photo = mSceneObjHolder->mPhoto;
    if (!photo->mIsStopMovement || !al::isPadShaken(0, 0.4f)) return false;
    photo->mIsStopMovement = false;
    return true;
}

bool DemoSceneObjHolder::isPhotoEnableSkip()
{
    PhotoLayout* photo = mPhoto;
    if (!photo) return true;
    return photo->isEnableSkip();
}
