#include "Layout/FileInfo.hpp"
#include "Library/Cfl/StoreData.hpp"
#include "Library/Crt/MemoryClear.hpp"
#include "Library/Nerve/ProductStateStageNrvDestroy.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern u8 data_003E29E0[];

GameDataFile::GameDataFile()
{
    mCourseList = NULL;
    mCoinNum = 0;
    unk5 = 0;
    mPowerUp = 0;
    mCourseIndex = 0;
    mStockItem = 0;
    mTotalCoinNum = 0;
    mIsLuigi = false;
    mMysteryBoxOrder = 0;
    mPlayedMysteryBoxStageType = 0xFF;
    mMysteryBoxCoinFlags = 0;
    mMysteryBoxLongCoinFlags = 0;
    mPhotoFlags = 0;
    mFlags = NULL;
    mMii = NULL;
    field<s32>(this, 0x28) = 0;
    field<s32>(this, 0x2C) = 0;
    mCourseNum = 0;
    mCourses = NULL;
    mKinopioGameOverIndex = 0;
    mMysteryBoxLongCoinFlags2 = 0;
    mPlayerLeft = 4;
    mCollectCoinNum = 0;
    mMetMiiIndex = 0;
    mFlags = new NamedFlags((const char**)data_003E29E0, 0x1F);
    void* mii = operator new(0x60);
    mMii = (cfl::StoreData*)mii;
    __aeabi_memclr(mii, 0x60);
}
