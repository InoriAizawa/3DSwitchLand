#include "Library/Nerve/CourseSelectStateExitNrvChangePlayer.hpp"

#include "Layout/CourseList.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Scene/CourseSelectStateExit.hpp"
#include "Sequence/ProductStageStartParam.hpp"
#include "Types.hpp"

void CourseSelectStateExitNrvChangePlayer::execute(al::NerveKeeper* a1)
{
    CourseSelectStateExit* host = (CourseSelectStateExit*)a1->mHost;
    s32 serialIndex = host->mScene->mCursor->calcSerialIndex();
    host->mStartParam->setCourse(serialIndex);
    host->kill();
}
