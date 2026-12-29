#include "Save/CourseCollectCoinNum.hpp"

#include "Layout/FileInfo.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Save/MysteryBoxDataWrite.hpp"
#include "Scene/CourseSelectCourseParts.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

// Three for a course, two for a long mystery box and one for a short one.
s32 rp::getCourseCollectCoinNum(s32 serialIndex)
{
    s32 courseId[2];
    s32 coinNum;
    new (courseId) CourseId(serialIndex);
    if (!((CourseId*)courseId)->isMysteryBox()) {
        coinNum = 3;
    } else if (getGameDataHolder()->getCurrentFile()->getMysteryBox(serialIndex)->isLongStage()) {
        coinNum = 2;
    } else {
        coinNum = 1;
    }
    return coinNum;
}
