#include "Library/Nerve/CourseSelectPlayerNrvRunToWorld.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/MessageWindowStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/CourseSelectPlayerNrvRunToWorldEnd.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Scene/CourseSelectPlayer.hpp"

void CourseSelectPlayerNrvRunToWorld::execute(al::NerveKeeper* a1)
{
    CourseSelectPlayer* host = (CourseSelectPlayer*)a1->mHost;
    if (host->updateRun() >= 40.0f) return;
    al::setNerve((al::LiveActor*)host, &sCourseSelectPlayerNrvRunToWorldEnd);
}
