#include "Library/Nerve/CourseSelectCourseNrvBoardEnd.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/CollectCoinBoard.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/CollectCoinBoardNrvOpen.hpp"
#include "Library/Nerve/CourseSelectCourseNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Scene/CourseSelectCourse.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"

void CollectCoinBoard::startOpen()
{
    al::setNerve((al::LiveActor*)this, &sCollectCoinBoardNrvOpen);
}

void CourseSelectCourseNrvBoardEnd::execute(al::NerveKeeper* a1)
{
    CourseSelectCourse* host = (CourseSelectCourse*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) host->mCollectCoinBoard->startOpen();
    if (host->mCollectCoinBoard->mIsAlive) return;
    al::setNerve((al::LiveActor*)host, &sCourseSelectCourseNrvWait);
}
