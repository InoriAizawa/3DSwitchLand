#include "Layout/CourseList.hpp"
#include "Save/GameDataFileRead.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Sequence/LastWorldSecondHalf.hpp"
#include "Stage/CourseType.hpp"
#include "System/GameSystem.hpp"
#include "Types.hpp"

s32 CourseId::getCourseNumber()
{
    CourseList* courseList = rp::getCourseList();
    s32 worldIndex = mWorldIndex;
    s32 courseIndex = mCourseIndex;
    CourseList* courseList2 = courseList;
    s32 courseNum = courseIndex;
    s32 i = 0;
    if (courseIndex > 0) {
        CourseEntry** courses = courseList2->mWorldTable->mWorlds[worldIndex]->mCourses;
        do {
            CourseEntry* course = courses[i];
            i++;
            if (course->mType != cCourseType_Normal) courseIndex--;
        } while (i < courseNum);
    }
    s32 courseNumber = courseIndex + 1;
    if (isLastWorldSecondHalf(worldIndex)) courseNumber += 5;
    return courseNumber;
}
