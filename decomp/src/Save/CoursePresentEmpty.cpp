#include "Save/CoursePresentEmpty.hpp"

#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Save/KinopioHousePresentDataWrite.hpp"
#include "Save/MysteryBoxDataWrite.hpp"
#include "Scene/CourseSelectCourseParts.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

// Whether the mystery box or the present of the Toad House there has been emptied.
bool rp::isCoursePresentEmpty(s32 serialIndex)
{
    s32 courseId[2];
    bool isEmpty;
    new (courseId) CourseId(serialIndex);
    if (!((CourseId*)courseId)->isKinopioHousePresent()) {
        isEmpty = ((CourseId*)courseId)->isMysteryBox();
        if (isEmpty) {
            MysteryBoxData* mysteryBox = getGameDataHolder()->getCurrentFile()->getMysteryBox(serialIndex);
            return mysteryBox->mIsEmpty;
        }
    } else {
        KinopioHousePresentData* kinopioHousePresent = getGameDataHolder()->getCurrentFile()->getKinopioHousePresent(serialIndex);
        isEmpty = kinopioHousePresent->mIsEmpty;
    }
    return isEmpty;
}
