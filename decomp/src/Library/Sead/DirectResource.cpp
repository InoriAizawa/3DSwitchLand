#include "Library/Layout/WipeSimpleWait.hpp"
#include "Library/Sead/DirectResource.hpp"
#include "Library/Sead/ResourceLoadArg.hpp"
#include "Library/Sead/ResourceMgr.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

sead::DirectResource::~DirectResource()
{
    if ((mSettingFlags & 1) != 0) deleteArray(mRawData);
}

sead::DirectResource::DirectResource()
{
    mListNode.mPrev = NULL;
    mListNode.mNext = NULL;
    mListData = this;
    mList = NULL;
    sead::ResourceMgr* sResourceMgr2 = sResourceMgr;
    if (sResourceMgr2) sResourceMgr2->addResource_(this);
    mRawData = NULL;
    mRawSize = 0;
    mBufferSize = 0;
    mSettingFlags = 0;
}

void sead::DirectResource::doCreate_(u8* buffer, u32 bufferSize, sead::Heap* heap)
{

}

s32 sead::DirectResource::getLoadDataAlignment()
{
    return 4;
}
