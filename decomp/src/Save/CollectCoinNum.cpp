#include "Save/CollectCoinNum.hpp"

#include "Layout/FileInfo.hpp"
#include "Save/GameDataFlag.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Save/MysteryBoxDataWrite.hpp"
#include "Scene/CourseSelectCourseParts.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Sequence/PlaySessionAddCoin.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

s32 rp::getCollectCoinNum()
{
    s32 courseId[2];
    s32 coinNum;
    PlaySession* playSession = getPlaySession();
    s32 courseIndex = playSession->mCourseIndex;
    new (courseId) CourseId(courseIndex);
    if (!((CourseId*)courseId)->isMysteryBox()) {
        coinNum = 3;
    } else if (getGameDataHolder()->getCurrentFile()->getMysteryBox(courseIndex)->isLongStage()) {
        coinNum = 2;
    } else {
        coinNum = 1;
    }
    return coinNum;
}
