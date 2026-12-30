#include "Sequence/CourseListScenario.hpp"

#include "Layout/CourseList.hpp"
#include "System/GameSystem.hpp"
#include "Types.hpp"

s32 CourseList::getScenario(s32 worldIndex, s32 courseIndex)
{
    return mWorldTable->mWorlds[worldIndex]->mCourses[courseIndex]->mScenario;
}
