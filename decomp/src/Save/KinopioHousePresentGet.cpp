#include "Save/KinopioHousePresentGet.hpp"

#include "Layout/FileInfo.hpp"
#include "Save/GameDataCourseCtor.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Save/KinopioHousePresentDataWrite.hpp"
#include "Types.hpp"

KinopioHousePresentData* GameDataFile::getKinopioHousePresent(s32 courseIndex)
{
    return ((u32)mCourseNum > (u32)courseIndex ? &mCourses[courseIndex] : NULL)->mKinopioHousePresent;
}

bool rp::isClearMario(s32 courseIndex)
{
    return getGameDataHolder()->getCurrentFile()->isClearMario(courseIndex);
}
