#include "Save/MysteryBoxStart.hpp"

#include "Save/GameDataFlag.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Save/KinopioHousePresentDataWrite.hpp"
#include "Save/MysteryBoxDataWrite.hpp"
#include "Save/PlaySessionBegin.hpp"
#include "Scene/CourseSelectCourseParts.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Sequence/PlaySessionAddCoin.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

bool rp::isMysteryBoxOrPresentEmpty(s32 serialIndex)
{
    s32 presentCourseId[2];
    s32 courseId[2];
    bool isEmpty;
    new (courseId) CourseId(serialIndex);
    if (!((CourseId*)courseId)->isMysteryBox()) {
        new (presentCourseId) CourseId(serialIndex);
        isEmpty = ((CourseId*)presentCourseId)->isKinopioHousePresent();
        if (isEmpty) {
            KinopioHousePresentData* kinopioHousePresent = getGameDataHolder()->getCurrentFile()->getKinopioHousePresent(serialIndex);
            return kinopioHousePresent->mIsEmpty;
        }
    } else {
        MysteryBoxData* mysteryBox = getGameDataHolder()->getCurrentFile()->getMysteryBox(serialIndex);
        isEmpty = mysteryBox->mIsEmpty;
    }
    return isEmpty;
}

// Starts the play session of a mystery box.
MysteryBoxData* rp::openMysteryBox(s32 serialIndex)
{
    MysteryBoxData* mysteryBox = getGameDataHolder()->getCurrentFile()->getMysteryBox(serialIndex);
    const char* stageName = getMysteryBoxStageName(mysteryBox->mStageType);
    getPlaySession()->begin(stageName, serialIndex, mysteryBox);
    getPlaySession()->mMysteryBox = mysteryBox;
    if (!getGameDataHolder()->getCurrentFile()->isFlagOn("\203\176\203\130\203\145\203\212\201\133\203\173\203\142\203\116\203\130\217\211\203\166\203\214\203\103" /* ミステリーボックス初プレイ */)) mysteryBox->setStageType(0);
    mysteryBox->setOpened();
    return mysteryBox;
}
