#include "Library/Nerve/CourseSelectStateExitNrvEnterDokan.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Layout/CourseList.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/CourseSelectPlayerNrvDemoExit.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Scene/CourseSelectPlayer.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Scene/CourseSelectStateExit.hpp"
#include "Scene/SceneUtil.hpp"
#include "Sequence/ProductStageStartParam.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersCounterMii.hpp"
#include "Types.hpp"

bool CourseSelectPlayer::isDemoExitEnd()
{
    s32 v3;
    if (al::isNerve((al::LiveActor*)this, &sCourseSelectPlayerNrvDemoExit) && al::isActionEnd(mActor)) {
        v3 = 1;
    } else {
        v3 = 0;
    }
    return v3;
}

void CourseSelectStateExitNrvEnterDokan::execute(al::NerveKeeper* a1)
{
    s32 courseId[2];
    CourseSelectStateExit* host = (CourseSelectStateExit*)a1->mHost;
    CourseSelectPlayer* player = host->mScene->mPlayer;
    bool v = al::isFirstStep((al::IUseNerve*)host);
    if (v) {
        new (courseId) CourseId(host->mScene->mCursor->calcSerialIndex());
        bool isSpecialWorld = ((CourseId*)courseId)->isSpecialWorld();
        player->startDemoExit(isSpecialWorld ? "DemoDokanToWorldIn" : "DemoDokanToSpecialWorldIn");
        rp::stopBgm(0x28);
    }
    bool v10 = player->isDemoExitEnd();
    if (!v10) return;
    s32 worldIndex = host->mScene->mCursor->mCourseId.mWorldIndex;
    host->mStartParam->setWorldAndCourse(worldIndex < 9 ? worldIndex + 9 : worldIndex - 9, 0);
    host->kill();
}
