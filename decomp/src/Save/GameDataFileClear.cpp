#include "Save/GameDataFileClear.hpp"

#include "Layout/FileInfo.hpp"
#include "Save/GameDataCommonWrite.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

// With the last file goes what all files share, too.
void rp::clearGameDataFile(s32 fileIndex)
{
    getGameDataHolder()->getFile(fileIndex)->clear();
    if (!getGameDataHolder()->getFile(0)->isEmpty() || !getGameDataHolder()->getFile(1)->isEmpty() || !getGameDataHolder()->getFile(2)->isEmpty()) return;
    GameDataHolder* gameDataHolder = getGameDataHolder();
    gameDataHolder->mCommonData->clear();
}

// Whether the player has reached the top of the course's flagpole.
bool rp::isGoalTop(s32 serialIndex)
{
    s32 courseId[2];
    new (courseId) CourseId(serialIndex);
    bool isTop = ((CourseId*)courseId)->isStage();
    if (isTop) {
        if (getGameDataHolder()->getCurrentFile()->getGoalHeightRate(serialIndex) >= 0x64) {
            isTop = true;
        } else {
            isTop = false;
        }
    }
    return isTop;
}
