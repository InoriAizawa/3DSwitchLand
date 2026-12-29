#include "Save/CourseOpen.hpp"

#include "Layout/FileInfo.hpp"
#include "Save/GameDataFileCollectCoin.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Types.hpp"

// Whether the course is open but not played yet, or can be opened with star medals.
bool rp::isCourseNew(s32 serialIndex)
{
    bool isNew;
    if (!getGameDataHolder()->getCurrentFile()->isCourseNew(serialIndex)) {
        isNew = getGameDataHolder()->getCurrentFile()->isOpenableByCollectCoin(serialIndex);
        if (!isNew) return isNew;
    }
    isNew = true;
    return isNew;
}
