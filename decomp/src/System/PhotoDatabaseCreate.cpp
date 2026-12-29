#include "Raw.hpp"
#include "System/PhotoAllocator.hpp"
#include "System/PhotoArchiveCache.hpp"
#include "System/PhotoDatabase.hpp"
#include "System/PhotoDatabaseCreate.hpp"
#include "System/PhotoKey.hpp"
#include "Types.hpp"

extern u8 data_003DAE98[];

PhotoDatabase::PhotoDatabase()
{
    mIsInitialized = false;
    mIsCanceled = false;
    mKeys.mGrowNum = 32;
    mKeys.mCapacity = 0;
    mKeys.mMinCapacity = 0;
    mKeys.mBegin = NULL;
    mKeys.mEnd = NULL;
    mIsBroken[0] = false;
    mIsBroken[1] = false;
}

PhotoDatabase::~PhotoDatabase()
{
    PhotoKey* begin = mKeys.mBegin;
    if (begin) {
        nn::fnd::IAllocator* allocator = rp::getPhotoAllocator()->mAllocator;
        vcall<void>(allocator, 0x4, (s32)begin);
        mKeys.mEnd = NULL;
        mKeys.mBegin = NULL;
        mKeys.mCapacity = 0;
    }
    field<s32>(this, 0x0) = (s32)data_003DAE98; // the table of its parent, which has no other trace in the game
}
