#include "Layout/CollectCoinBoard.hpp"
#include "MapObj/CourseSelectWorld.hpp"
#include "Scene/CourseSelectCourse.hpp"
#include "Types.hpp"

void CourseSelectWorld::reactClosed()
{
    s32 courseIndex = mCourseIndex;
    CollectCoinBoard* collectCoinBoard = (mCourses.at(courseIndex))->mCollectCoinBoard;
    if (!collectCoinBoard) return;
    collectCoinBoard->startLock();
}
