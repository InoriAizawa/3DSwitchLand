#include "Save/GameDataCourseCtor.hpp"

#include "Library/Nerve/ProductStateStageNrvDestroy.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern u8 data_003E2A5C[];

GameDataCourse::GameDataCourse()
{
    mStageName = NULL;
    mState = 1;
    mFlags = NULL;
    mGoalHeightRate = 0;
    mMysteryBox = NULL;
    mKinopioHousePresent = NULL;
    mBestTime = 0;
    mMissNums[0] = 0;
    mMissNums[1] = 0;
    mFlags = new NamedFlags((const char**)data_003E2A5C, 6);
}
