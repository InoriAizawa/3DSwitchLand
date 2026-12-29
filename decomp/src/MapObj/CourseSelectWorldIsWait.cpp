#include "Library/Cfl/CflShape.hpp"
#include "Library/Nerve/CourseSelectWorldNrvWait.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "MapObj/CourseSelectWorld.hpp"
#include "System/StaticInitializersTaskThread.hpp"

bool CourseSelectWorld::isWait()
{
    return al::isNerve(this, &sCourseSelectWorldNrvWait);
}
