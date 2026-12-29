#include "Sequence/CourseListCollectCoin.hpp"

#include "Layout/CourseList.hpp"
#include "System/GameSystem.hpp"
#include "Types.hpp"

s32 CourseList::getCollectCoinNum(s32 serialIndex)
{
    WorldTable* worldTable = mWorldTable;
    s32 firstIndex = 0;
    s32 worldIndex = firstIndex;
    s32 worldNum = worldTable ? worldTable->mWorldNum : 0;
    if (worldNum > 0) {
        for (;;) {
            s32 courseNum = worldTable ? worldTable->mWorlds[worldIndex]->mCourseNum : 0;
            if (firstIndex <= serialIndex && serialIndex < firstIndex + courseNum) break;
            worldIndex++;
            firstIndex += courseNum;
            if (worldIndex >= worldNum) return 0;
        }
        return worldTable->mWorlds[worldIndex]->mCourses[serialIndex + firstIndex * -1]->mCollectCoinNum;
    }
    return 0;
}
