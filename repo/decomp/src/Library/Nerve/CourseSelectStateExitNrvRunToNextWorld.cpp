#include "Library/Nerve/CourseSelectStateExitNrvRunToNextWorld.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Layout/CourseList.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Scene/CourseSelectPlayer.hpp"
#include "Scene/CourseSelectStateExit.hpp"
#include "Scene/SceneUtil.hpp"
#include "Sequence/ProductStageStartParam.hpp"
#include "Types.hpp"

void CourseSelectStateExitNrvRunToNextWorld::execute(al::NerveKeeper* a1)
{
    CourseSelectStateExit* host = (CourseSelectStateExit*)a1->mHost;
    CourseSelectCursor** sceneMembers = &host->mScene->mCursor;
    CourseSelectCursor* p2 = *sceneMembers;
    CourseSelectCursor* p3 = sceneMembers[1];
    if (al::isStep((al::IUseNerve*)host, 0xF)) {
        ((CourseSelectPlayer*)p3)->tryRunToWorld(p2->mCourseId.mCourseIndex + 1);
        rp::stopBgm(0x14);
    }
    if (!al::isStep((al::IUseNerve*)host, 0x1E)) return;
    s32 serialIndex = p2->calcSerialIndex();
    host->mStartParam->setCourse(serialIndex + 1);
    host->kill();
}
