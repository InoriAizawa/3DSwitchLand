#include "Save/CoursePresentReceived.hpp"

#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Save/KinopioHousePresentDataWrite.hpp"
#include "Save/MysteryBoxDataWrite.hpp"
#include "Scene/CourseSelectCourseParts.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

// Whether something from StreetPass waits in the mystery box or Toad House there.
bool rp::isExistCoursePresent(s32 serialIndex)
{
    s32 presentCourseId[2];
    s32 courseId[2];
    new (courseId) CourseId(serialIndex);
    if (((CourseId*)courseId)->isMysteryBox()) {
        MysteryBoxData* mysteryBox = getGameDataHolder()->getCurrentFile()->getMysteryBox(serialIndex);
        if (!mysteryBox->mIsEmpty && mysteryBox->mIsReceived) return true;
    }
    new (presentCourseId) CourseId(serialIndex);
    if (((CourseId*)presentCourseId)->isKinopioHousePresent()) {
        KinopioHousePresentData* kinopioHousePresent = getGameDataHolder()->getCurrentFile()->getKinopioHousePresent(serialIndex);
        if (!kinopioHousePresent->mIsEmpty && kinopioHousePresent->hasPresent()) return true;
    }
    return false;
}
