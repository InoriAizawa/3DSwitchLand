#include "Save/CourseCollectCoinNumGet.hpp"

#include "Layout/CourseList.hpp"
#include "Layout/FileInfo.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Types.hpp"

s32 getCourseCollectCoinNum(s32 serialIndex)
{
    return getGameDataHolder()->getCurrentFile()->mCourseList->getCollectCoinNum(serialIndex);
}
