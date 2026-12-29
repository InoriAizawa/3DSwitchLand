#include "Library/Nerve/CourseSelectSceneNrvOpenCourse.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/CourseList.hpp"
#include "Layout/CourseSelectLayout.hpp"
#include "Layout/FileInfo.hpp"
#include "Library/Audio/BgmPlayer.hpp"
#include "Library/Layout/WipeSimple.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/CourseSelectSceneNrvDemoEnd.hpp"
#include "Library/Nerve/CourseSelectWorldNrvOpenCourse.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Sound/SeVolume.hpp"
#include "MapObj/CourseSelectWorld.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Save/CourseListStageCourse.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Scene/CourseSelectPlayer.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Scene/CourseSelectSceneUtil.hpp"
#include "Scene/SceneUtil.hpp"
#include "Sequence/ProductStageStartParam.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

void CourseSelectSceneNrvOpenCourse::execute(al::NerveKeeper* a1)
{
    const char* demoName;
    CourseSelectPlayer* player;
    s32 openFrame;
    CourseSelectScene* host = (CourseSelectScene*)a1->mHost;
    s32 serialIndex = host->mCursor->calcSerialIndex();
    if (al::isFirstStep((al::IUseNerve*)host)) {
        host->mLayout->setActive(false);
        host->mCinemaFrame->startClose(-1);
        host->mLayout->hideFrame(true);
        pauseBgm(0x2D);
        al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeSyConfirmYes");
        s32 isKoopa = isKoopaMiniature(getCourseMiniatureName((s32)host->mStartParam, serialIndex));
        ProductStageStartParam* startParam = host->mStartParam;
        if (startParam->getWorldIndex() == 0) {
            demoName = "SurpriseFirst";
            player = host->mPlayer;
        } else {
            player = host->mPlayer;
            if (isKoopa == 0) {
                player->startDemo("SurpriseSecond");
                goto L33;
            }
            demoName = "SurpriseKoopa";
        }
        player->startDemo(demoName);
    }
L33:;
    if (isExistCourseLock(serialIndex)) {
        openFrame = 0x87;
    } else {
        openFrame = 0x69;
    }
    if (al::isStep((al::IUseNerve*)host, openFrame)) host->mWorld->startOpenCourse();
    host->updateActors(1);
    al::holdSeVolume("\203\122\201\133\203\130\203\215\203\142\203\116\211\360\217\234\203\146\203\202" /* コースロック解除デモ */, 0xA, 0xA, 1);
    if (!host->mPlayer->isWait()) return;
    openCourse(serialIndex);
    host->mLayout->updateCourseStates();
    host->mWorld->updateRoads();
    host->mWorld->updateCurrentCourse();
    al::setNerve((al::LiveActor*)host, &sCourseSelectSceneNrvDemoEnd);
    rp::resumeAllBgm(0x1E);
}

void CourseSelectWorld::startOpenCourse()
{
    al::setNerve(this, &sCourseSelectWorldNrvOpenCourse);
}

void openCourse(s32 serialIndex)
{
    getGameDataHolder()->getCurrentFile()->openCourse(serialIndex);
}
