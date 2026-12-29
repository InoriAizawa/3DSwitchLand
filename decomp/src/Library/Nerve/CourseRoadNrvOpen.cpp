#include "Library/Nerve/CourseRoadNrvOpen.hpp"

#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorAnimEnd.hpp"
#include "Library/Nerve/CourseRoadNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/CourseRoad.hpp"

void CourseRoadNrvOpen::execute(al::NerveKeeper* a1)
{
    CourseRoad* host = (CourseRoad*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Open");
    if (!al::isMtsAnimEnd(host)) return;
    al::setNerve(host, &sCourseRoadNrvWait);
}
