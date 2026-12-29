#include "Library/Nerve/CourseSelectStateStartNrvStretchPath.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/CourseSelectStateStartNrvSave.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/CourseSelectWorld.hpp"
#include "Player/PlayerDecorationCreate.hpp"
#include "Scene/CourseSelectPlayer.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Scene/CourseSelectStateStart.hpp"
#include "Sequence/ProductStageStartParam.hpp"
#include "Sequence/ProductStateTitleExeRemoveAllFile.hpp"

void CourseSelectStateStartNrvStretchPath::execute(al::NerveKeeper* a1)
{
    CourseSelectStateStart* host = (CourseSelectStateStart*)a1->mHost;
    CourseSelectPlayer** sceneMembers = &host->mScene->mPlayer;
    CourseSelectPlayer* p2 = *sceneMembers;
    CourseSelectPlayer* p3 = sceneMembers[1];
    if (al::isFirstStep((al::IUseNerve*)host)) p2->startDemo("PathStretch");
    if (al::isStep((al::IUseNerve*)host, 0xF)) ((CourseSelectWorld*)p3)->startStretchPath();
    if (al::isGreaterStep((al::IUseNerve*)host, 0xF) && p2->isWait() && ((CourseSelectWorld*)p3)->isWait()) {
        host->unk29 = 1;
        openNextRoad(host->mStartParam->calcSerialIndex());
        al::setNerve((al::LiveActor*)host, &sCourseSelectStateStartNrvSave);
        if (rp::isKoopaRunawayCourse(host->mStartParam->calcSerialIndex())) p2->mWaitActionName = "WaitPanic";
    }
}
