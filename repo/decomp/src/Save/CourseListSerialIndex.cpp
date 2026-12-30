#include "Save/CourseListSerialIndex.hpp"

#include "Demo/PhotoFlag.hpp"
#include "Layout/CourseList.hpp"
#include "System/GameSystem.hpp"
#include "Types.hpp"

s32 CourseList::calcSerialIndexFromStageIndex(s32 stageIndex)
{
    s32 i = 0;
    s32 restNum = stageIndex;
    s32 worldIndex = i;
    for (;;) {
        WorldTable* worldTable = mWorldTable;
        if (worldTable->mWorldNum <= worldIndex) break;
        s32 j = 0;
        WorldEntry* worlds = worldTable->mWorlds[worldIndex];
        if (worlds->mCourseNum > 0) {
            for (;;) {
                if (isCourseTypeStage(worlds->mCourses[j]->mType)) {
                    s32 v3 = restNum;
                    restNum--;
                    if (v3 <= 0) break;
                }
                j++;
                i++;
                if (worlds->mCourseNum <= j) goto L1D;
            }
            return i;
        }
    L1D:;
        worldIndex++;
    }
    return -1;
}
