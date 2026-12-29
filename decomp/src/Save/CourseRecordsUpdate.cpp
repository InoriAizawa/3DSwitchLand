#include "Save/CourseRecordsUpdate.hpp"

#include "Layout/CourseList.hpp"
#include "Library/Cfl/StoreData.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Raw.hpp"
#include "Save/GameDataCommonWrite.hpp"
#include "Save/GameDataFileRead.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Types.hpp"

void updateCourseRecords(u16* bestTimes, cfl::StoreData* mii)
{
    GameDataHolder* gameDataHolder = getGameDataHolder();
    gameDataHolder->mCommonData->updateCourseRecords(bestTimes, mii, 0);
}

// A time that came by StreetPass counts if it is better than the one there, and not more than 20 below the player's own.
s32 GameDataCommon::updateCourseRecords(u16* bestTimes, cfl::StoreData* mii, s32 a3)
{
    s32 updateNum = 0;
    CourseList* courseList = rp::getCourseList();
    for (s32 j = 0; courseList->mStageCourseNum > j; j++) {
        CourseRecordTable* courseRecords = mCourseRecords;
        s32 bestTime = bestTimes[j];
        s32 oldTime = courseRecords->mTimes[j] & ~0x8000;
        if (bestTime != 0) {
            if (oldTime != 0) {
                s32 v2 = bestTime;
                if ((u32)oldTime <= (u32)v2) {
                    if (oldTime != v2) goto L47;
                    s32 v8 = j * 3;
                    bool v9 = isEqualMii(mii, (cfl::StoreData*)((u8*)courseRecords->mMiis + v8 * 32));
                    if (!v9) goto L47;
                    memcpy((u8*)mCourseRecords->mMiis + v8 * 32, mii, 0x60);
                    goto L47;
                }
            }
            if ((u32)bestTime < 0x3E8) {
                s32 fileBestTime = rp::getBestTimeOfAllFiles(courseList->calcSerialIndexFromStageIndex(j), NULL);
                if (fileBestTime == 0) {
                    bestTime |= 0x8000;
                } else {
                    s32 minTime = fileBestTime - 0x14 > 1 ? fileBestTime - 0x14 : 1;
                    if (minTime > bestTime) goto L47;
                }
                mCourseRecords->mTimes[j] = bestTime;
                memcpy(&mCourseRecords->mMiis[j], mii, 0x60);
                updateNum++;
            }
        }
    L47:;
    }
    return updateNum;
}
