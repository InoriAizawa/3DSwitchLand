#include "Library/Resource/ArchiveLoad.hpp"

#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Nn/RomFsArchive.hpp"
#include "Library/Nn/UnitHeap.hpp"
#include "Library/Nn/UnitHeapParts.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Sead/sead__ArchiveRes.hpp"
#include "Raw.hpp"
#include "Scene/FileLoader.hpp"
#include "Scene/SceneHeapSetter.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersCounterMii.hpp"
#include "Types.hpp"

extern u8 sRomFsArchiveHeapBuffer[4480];
extern s32 sRomFsArchiveHeapGuard;
extern nn::fnd::UnitHeap sRomFsArchiveUnitHeap;

nn::fs::RomFsArchive* nn::fs::RomFsArchive::allocate()
{
    s32 isStoreFailed;
    s32 oldCounter;
    s32 isUnlockStoreFailed;
    s32 v12;
    s32 v13;
    s32 isLocked = 1;
    if (tls() != sRomFsArchiveHeapLock.mOwner) {
        do {
            s32 counter = ldrex((s32)&sRomFsArchiveHeapLock);
            if (counter <= 0) {
                clrex();
                isLocked = 0;
                break;
            }
            isStoreFailed = strex(-counter, (s32)&sRomFsArchiveHeapLock);
        } while (isStoreFailed != 0);
        if (isLocked != 0) {
            sRomFsArchiveHeapLock.mOwner = tls();
        } else {
            sRomFsArchiveHeapLock.enterImplWithoutBarrier();
        }
    }
    sRomFsArchiveHeapLockCount++;
    if ((sRomFsArchiveHeapGuard & 1) == 0 && __cxa_guard_acquire(&sRomFsArchiveHeapGuard)) new ((void*)&sRomFsArchiveUnitHeap) nn::fnd::UnitHeap(0x118, (s32)sRomFsArchiveHeapBuffer, 0x1180, 4, 0);
    sRomFsArchiveHeap = &sRomFsArchiveUnitHeap;
    void* archive = sRomFsArchiveUnitHeap.alloc();
    s32 lockCount = sRomFsArchiveHeapLockCount - 1;
    sRomFsArchiveHeapLockCount = lockCount;
    if (lockCount == 0) {
        sRomFsArchiveHeapLock.mOwner = 0;
        do {
            oldCounter = ldrex((s32)&sRomFsArchiveHeapLock);
            isUnlockStoreFailed = strex(-oldCounter, (s32)&sRomFsArchiveHeapLock);
        } while (isUnlockStoreFailed != 0);
        if (-oldCounter > 1) v12 = ::svc<0x22, 0x3f>(v13, sAddressArbiter, (s32)&sRomFsArchiveHeapLock, 0, 1, (s32)&sRomFsArchiveHeapLock, (s32)archive);
    }
    return (nn::fs::RomFsArchive*)archive;
}

sead::ArchiveRes* al::loadArchive(const sead::SafeString& path)
{
    sead::FormatFixedSafeString<256> archivePath("%s.szs", path.cstr());
    return alProjectInterface::getSystemKit()->mFileLoader->loadArchive(archivePath, NULL);
}

al::ByamlIter::ByamlIter(const al::ByamlIter& other)
{
    mHeader = other.mHeader;
    mRootNode = other.mRootNode;
}
