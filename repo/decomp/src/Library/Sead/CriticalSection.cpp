#include "Library/Sead/CriticalSection.hpp"

#include "Raw.hpp"
#include "Types.hpp"

sead::CriticalSection::~CriticalSection()
{

}

sead::CriticalSection::CriticalSection()
{
    s32 isStoreFailed;
    mLock.mLock = 0;
    do {
        s32 lockValue = ldrex((s32)&mLock);
        isStoreFailed = strex(1, (s32)&mLock);
    } while (isStoreFailed != 0);
    mLock.mOwner = 0;
    mLock.mLockCount = 0;
}
