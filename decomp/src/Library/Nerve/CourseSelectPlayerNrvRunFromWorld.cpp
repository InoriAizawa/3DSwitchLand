#include "Library/Nerve/CourseSelectPlayerNrvRunFromWorld.hpp"

#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/CourseSelectPlayerNrvRunEnd.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Scene/CourseSelectPlayer.hpp"
#include "Scene/CourseSelectPlayerRunDirection.hpp"

void CourseSelectPlayerNrvRunFromWorld::execute(al::NerveKeeper* a1)
{
    CourseSelectPlayer* host = (CourseSelectPlayer*)a1->mHost;
    if (host->updateRun() > 80.0f) return;
    al::setNerve((al::LiveActor*)host, &sCourseSelectPlayerNrvRunEnd);
}
