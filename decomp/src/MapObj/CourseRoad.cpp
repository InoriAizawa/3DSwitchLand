#include "MapObj/CourseRoad.hpp"

#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/CourseRoadNrvHide.hpp"
#include "Library/Nerve/CourseRoadNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/CourseSelectWorldParts.hpp"
#include "Types.hpp"

void CourseRoad::init(const al::ActorInitInfo& info)
{
    al::initChildActorWithArchiveNameNoPlacementInfo(this, info, "CourseRoad", NULL);
    al::initNerve(this, &sCourseRoadNrvWait, 0);
    makeActorAppeared();
}

void CourseRoad::setOpen(bool isOpen)
{
    if (!isOpen) {
        if (!al::isNerve(this, &sCourseRoadNrvHide)) al::setNerve(this, &sCourseRoadNrvHide);
    } else if (!al::isNerve(this, &sCourseRoadNrvWait)) {
        al::setNerve(this, &sCourseRoadNrvWait);
    }
}

CourseRoad::CourseRoad()
    : al::MapObjActor("\203\122\201\133\203\130\223\271" /* コース道 */)
{

}

void CourseRoadNrvWait::execute(al::NerveKeeper* a1)
{
    CourseRoad* host = (CourseRoad*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::tryStartAction(host, "Wait");
}
