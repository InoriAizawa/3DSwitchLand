#include "Save/CourseListStageCourse.hpp"

#include "Demo/PhotoFlag.hpp"
#include "Layout/CourseList.hpp"
#include "Save/GameDataFileRead.hpp"
#include "Stage/CourseType.hpp"
#include "System/GameSystem.hpp"
#include "Types.hpp"

s32 getStageCourseNum()
{
    CourseList* courseList = rp::getCourseList();
    return courseList->mStageCourseNum;
}

bool CourseList::isStage(s32 serialIndex)
{
    CourseType type = cCourseType_Normal;
    WorldTable* worldTable = mWorldTable;
    s32 firstIndex = 0;
    s32 worldIndex = firstIndex;
    s32 worldNum = worldTable ? worldTable->mWorldNum : type;
    if (worldNum > 0) {
        for (;;) {
            CourseType courseNum = (CourseType)(!worldTable ? type : worldTable->mWorlds[worldIndex]->mCourseNum);
            if (firstIndex <= serialIndex && serialIndex < firstIndex + courseNum) break;
            worldIndex++;
            firstIndex += courseNum;
            if (worldIndex >= worldNum) return isCourseTypeStage(type);
        }
        type = worldTable->mWorlds[worldIndex]->mCourses[serialIndex + firstIndex * -1]->mType;
    }
    return isCourseTypeStage(type);
}

const char* getCourseMiniatureName(s32 unused, s32 serialIndex)
{
    CourseList* courseList = rp::getCourseList();
    WorldTable* worldTable = courseList->mWorldTable;
    s32 firstIndex = 0;
    s32 worldIndex = firstIndex;
    s32 worldNum = worldTable ? worldTable->mWorldNum : 0;
    if (worldNum > 0) {
        for (;;) {
            s32 courseNum = worldTable ? worldTable->mWorlds[worldIndex]->mCourseNum : 0;
            if (firstIndex <= serialIndex && serialIndex < firstIndex + courseNum) break;
            worldIndex++;
            firstIndex += courseNum;
            if (worldIndex >= worldNum) return NULL;
        }
        return worldTable->mWorlds[worldIndex]->mCourses[serialIndex + firstIndex * -1]->mMiniatureName;
    }
    return NULL;
}
