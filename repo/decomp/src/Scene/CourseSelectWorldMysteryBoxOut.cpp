#include "Library/LiveActor/ActorActionStart.hpp"
#include "MapObj/CourseSelectWorld.hpp"
#include "Scene/CourseMiniature.hpp"
#include "Scene/CourseSelectCourse.hpp"
#include "Types.hpp"

void CourseSelectWorld::startMysteryBoxOut()
{
    s32 courseIndex = mCourseIndex;
    al::tryStartAction((mCourses.at(courseIndex))->mMiniature->mModel, "Out");
}
