#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/CourseList.hpp"
#include "Layout/CourseSelectLayout.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/CourseSelectSceneNrvChangePlayer.hpp"
#include "Library/Nerve/CourseSelectSceneNrvExit.hpp"
#include "Library/Nerve/CourseSelectSceneNrvOpenCourse.hpp"
#include "Library/Nerve/CourseSelectSceneNrvStretchPath.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Sound/SeStop.hpp"
#include "MapObj/CourseSelectWorld.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Save/CourseState.hpp"
#include "Save/GameDataFileCollectCoin.hpp"
#include "Scene/CourseSelectPlayer.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Scene/CourseSelectScenePause.hpp"
#include "Scene/CourseSelectSceneUtil.hpp"
#include "Scene/CourseSelectStateExit.hpp"
#include "Scene/SceneUtil.hpp"
#include "Sequence/ProductStageStartParam.hpp"
#include "Sequence/ProductStateStageSceneInit.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

void CourseSelectScene::exeWait()
{
    s32 b18[2];
    if (al::isFirstStep((al::IUseNerve*)this)) mLayout->setActive(true);
    if (rp::isPadTriggerStartOrSelect(0) && !mWipeHolder->isAnyActive()) {
        al::setNerve((al::LiveActor*)this, &sCourseSelectSceneNrvPause);
        return;
    }
    if (mLayout->isTouched()) {
        s32 touchedCourse = mLayout->getTouchedCourse();
        mCursor->setTouchedCourse(touchedCourse);
    }
    if (mCursor->isDecidedChangePlayer(mPlayer, mLayout)) {
        al::setNerve((al::LiveActor*)this, &sCourseSelectSceneNrvChangePlayer);
        return;
    }
    mCursor->updateCourse(mPlayer);
    s32 v12 = mCursor->calcSerialIndex();
    mLayout->mSerialIndex = v12;
    mLayout->updateFrame(mPlayer, mCursor->mCourseId.mWorldIndex);
    mWorld->mCourseIndex = mCursor->mCourseId.mCourseIndex;
    mWorld->updateIcons(mPlayer);
    updateActors(1);
    if (mPlayer->isWait() && rp::isNeedStretchPath(mStartParam, v12)) {
        al::setNerve((al::LiveActor*)this, &sCourseSelectSceneNrvStretchPath);
        return;
    }
    if (!mWipeHolder->isAnyActive() && mCursor->updateWorld(mPlayer, mLayout)) {
        bool v47 = mPlayer->isRunToWorld();
        CourseSelectStateExit* stateExit = mStateExit;
        if (!v47) {
            stateExit->setChangeWorld();
        } else {
            stateExit->setRunToWorld();
        }
        al::setNerve((al::LiveActor*)this, &sCourseSelectSceneNrvExit);
        return;
    }
    if (mCursor->isDecided(mPlayer)) {
        new (b18) CourseId(v12);
        if (!isCourseClosed(v12)) {
            if (!((CourseId*)b18)->isDokan()) {
                mStartParam->setCourse(v12);
                if (!((CourseId*)b18)->isMysteryBox()) {
                    requestPreLoadStage();
                    mStateExit->setEnterCourse();
                } else {
                    mStateExit->setEnterMysteryBox();
                }
            } else {
                mStateExit->setEnterDokan();
            }
            al::setNerve((al::LiveActor*)this, &sCourseSelectSceneNrvExit);
            return;
        }
        if (!isOpenableByCollectCoin(v12)) {
            mWorld->reactClosed();
            al::stopSeByName(&((al::IUseAudioKeeper&)*this), "SeSyCourseCourseInvalid", 0);
            al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeSyCourseCourseInvalid");
            return;
        }
        al::setNerve((al::LiveActor*)this, &sCourseSelectSceneNrvOpenCourse);
    }
}
