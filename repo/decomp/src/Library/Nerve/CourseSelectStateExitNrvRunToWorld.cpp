#include "Library/Nerve/CourseSelectStateExitNrvRunToWorld.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Layout/CourseList.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Scene/CourseSelectPlayer.hpp"
#include "Scene/CourseSelectStateExit.hpp"
#include "Scene/SceneUtil.hpp"
#include "Sequence/ProductStageStartParam.hpp"
#include "Types.hpp"

void CourseSelectStateExitNrvRunToWorld::execute(al::NerveKeeper* a1)
{
    CourseSelectStateExit* host = (CourseSelectStateExit*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) rp::stopBgm(0x14);
    if (!al::isStep((al::IUseNerve*)host, 0xF)) return;
    s32 courseIndex = 0;
    bool isRunToWorld = host->mScene->mPlayer->isRunToWorld();
    CourseSelectCursor* cursor = host->mScene->mCursor;
    s32 cursorCourseIndex = cursor->mCourseId.mCourseIndex;
    if (isRunToWorld && cursorCourseIndex < 0) courseIndex = host->mStartParam->getCourseNum(cursor->mCourseId.mWorldIndex) - 1;
    host->mStartParam->setWorldAndCourse(host->mScene->mCursor->mCourseId.mWorldIndex, courseIndex);
    host->kill();
}
