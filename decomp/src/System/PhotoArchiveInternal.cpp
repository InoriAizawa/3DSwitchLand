#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Raw.hpp"
#include "System/PhotoArchiveInternal.hpp"
#include "Types.hpp"

extern u8 data_003DADE0[];
extern u8 data_003DAEB8[];
extern const char* sPhotoInternalMountName;

bool PhotoArchiveInternal::mount()
{
    if (mIsMounted) return false;
    s32 result = nn::fs::mountSharedExtSaveData(sPhotoInternalMountName);
    s32 isSuccess = (result >> 0x1F) + 1;
    mIsMounted = isSuccess;
    if (isSuccess == 0) nn::applet::handleFailedResult(result);
    return mIsMounted;
}

void PhotoArchiveInternal::unmount()
{
    if (mIsMounted) {
        s32 result = nn::fs::Unmount(sPhotoInternalMountName);
        if ((result & (s32)0x80000000) < 0) nn::applet::handleFailedResult(result);
        mIsMounted = false;
    }
}

PhotoArchiveInternal::PhotoArchiveInternal()
{
    unk4 = (s32)data_003DADE0;
    mIsMounted = false;
}

void PhotoArchiveInternal::vf00()
{
    field<s32>(this, 0x0) = (s32)data_003DAEB8;
}

bool PhotoArchiveInternal::isMounted()
{
    return mIsMounted;
}
