#include "Scene/CourseSelectStateExitChangeWorld.hpp"

#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/CourseSelectStateExitNrvChangeWorld.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Scene/CourseSelectStateExit.hpp"

void CourseSelectStateExit::setChangeWorld()
{
    al::setNerve((al::LiveActor*)this, &sCourseSelectStateExitNrvChangeWorld);
}
