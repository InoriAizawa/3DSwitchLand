#include "Library/Nn/AppletSession.hpp"
#include "Library/Resource/ArchiveFileEntry.hpp"
#include "Library/Resource/FileLoaderLock.hpp"
#include "Library/Sead/FileDevice.hpp"
#include "Library/Sead/Resource.hpp"
#include "Library/Sead/ResourceLoadArg.hpp"
#include "Library/Sead/TextStreamFormat.hpp"
#include "Library/Sead/sead__ArchiveRes.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

al::ArchiveEntry::ArchiveEntry()
{
    new (&mLoadArg) sead::SafeString(&cEmptyString[0]);
    mLoadArg.mInstanceHeap = NULL;
    mLoadArg.mLoadDataHeap = NULL;
    mLoadArg.mInstanceAlignment = 32;
    mLoadArg.mLoadDataAlignment = 0;
    mLoadArg.mLoadDataBuffer = NULL;
    mLoadArg.mLoadDataBufferSize = 0;
    field<s32>(this, 0xAC) = 0;
    mLoadArg.mDevice = NULL;
    mLoadArg.mDivSize = 0;
    mResource = NULL;
}

void al::ArchiveEntry::load()
{
    {
        al::FileLoaderLock fileLoaderLock;
        sead::Resource* resource = sResourceMgr->tryLoad(mLoadArg, "narc", NULL);
        sead::ArchiveRes* archiveRes = sead::DynamicCast<sead::ArchiveRes>(resource);
        mResource = archiveRes;
        s32 lastRawError = mLoadArg.mDevice->getLastRawError();
        if ((lastRawError & (s32)0x80000000) < 0 && (s32)((u32)lastRawError >> 0x1F) != 0) nn::err::throwFatalResult(lastRawError);
    }
    finishLoad();
}
