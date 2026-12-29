#include "Library/Nerve/CourseRoadNrvHide.hpp"

#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/CourseRoad.hpp"

void CourseRoadNrvHide::execute(al::NerveKeeper* a1)
{
    CourseRoad* host = (CourseRoad*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::tryStartAction(host, "Hide");
}
