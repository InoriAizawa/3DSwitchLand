#include "Library/Nerve/CourseSelectSceneNrvStart.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/CourseSelectLayout.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/CourseSelectSceneNrvExit.hpp"
#include "Library/Nerve/CourseSelectSceneNrvWait.hpp"
#include "Library/Nerve/CourseSelectStateExitNrvRunToNextWorld.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Scene/CourseSelectStateExit.hpp"
#include "Scene/CourseSelectStateStart.hpp"
#include "Sequence/ProductStageStartParam.hpp"
#include "Sequence/ProductStateTitleExeRemoveAllFile.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

void CourseSelectStateExit::setRunToNextWorld()
{
    al::setNerve((al::LiveActor*)this, &sCourseSelectStateExitNrvRunToNextWorld);
}

void CourseSelectSceneNrvStart::execute(al::NerveKeeper* a1)
{
    CourseSelectScene* host = (CourseSelectScene*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) host->mLayout->setActive(false);
    if (al::updateNerveState((al::IUseNerve*)host)) {
        if (host->mStateStart->unk29 == 0 || !rp::isKoopaRunawayCourse(host->mStartParam->calcSerialIndex())) {
            al::setNerve((al::LiveActor*)host, &sCourseSelectSceneNrvWait);
        } else {
            host->mStateExit->setRunToNextWorld();
            al::setNerve((al::LiveActor*)host, &sCourseSelectSceneNrvExit);
        }
    }
    host->updateActors((s8)host->mStateStart->unk28);
}
