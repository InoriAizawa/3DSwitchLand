#include "Library/Resource/FileLoader.hpp"

#include "Library/Effect/CommandListCacheBuffer.hpp"
#include "Library/Nn/GxlowVram.hpp"
#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "Library/Nn/NngxVertexSource.hpp"
#include "Library/Resource/ArchiveFileEntry.hpp"
#include "Library/Resource/SoundItemEntry.hpp"
#include "Library/Resource/SoundItemEntryList.hpp"
#include "Library/Sead/DelegateThread.hpp"
#include "Library/Sead/GameFrameworkCtr.hpp"
#include "Library/Sead/GfxMemoryMgrCtr.hpp"
#include "Library/Sead/ThreadDelegate.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void* constructArray(void*, void*, s32, s32);
extern s32 data_003A2AE8;
extern s32 data_003A2AEC;
extern u8 data_003DAB8C[];

al::ArchiveEntryList::ArchiveEntryList()
{
    mMaxEntryNum = 0;
    mEntries = NULL;
    mEntryNum = 0;
    void* p = allocFromHeap(0xBC08, NULL, 4);
    if (p) {
        field<s32>(p, 0x0) = 0xBC;
        field<s32>(p, 0x4) = 0x100;
        constructArray((u8*)p + 0x8, (void*)&construct<al::ArchiveEntry>, 0xBC, 0x100);
        if ((s32)((u8*)p + 0x8) != 0) {
            mEntries = (al::ArchiveEntry*)((u8*)p + 0x8);
            mMaxEntryNum = 0x100;
        }
    }
}

al::SoundItemEntryList::SoundItemEntryList()
{
    mMaxEntryNum = 0;
    mEntries = NULL;
    mEntryNum = 0;
    void* p = allocFromHeap(0x18608, NULL, 4);
    if (p) {
        field<s32>(p, 0x0) = 0x9C;
        field<s32>(p, 0x4) = 0x280;
        constructArray((u8*)p + 0x8, (void*)&construct<al::SoundItemEntry>, 0x9C, 0x280);
        if ((s32)((u8*)p + 0x8) != 0) {
            mEntries = (al::SoundItemEntry*)((u8*)p + 0x8);
            mMaxEntryNum = 0x280;
        }
    }
}

al::FileLoaderThread::FileLoaderThread(s32 priority)
{
    mThread = NULL;
    void* thread = operator new(0x88);
    void* p2 = thread;
    if (p2) {
        void* delegate = operator new(16);
        if (delegate) {
            s32 v3 = data_003A2AEC;
            field<s32>(delegate, 0x8) = data_003A2AE8;
            field<s32>(delegate, 0xC) = v3;
            field<s32>(delegate, 0x0) = (s32)data_003DAB8C;
            field<s32>(delegate, 0x4) = (s32)this;
        }
        new (p2) sead::DelegateThread("\203\164\203\100\203\103\203\213\203\215\201\133\203\150\203\130\203\214\203\142\203\150" /* ファイルロードスレッド */, (sead::ThreadDelegate*)delegate, NULL, priority, 0, 0x7FFFFFFF, 0x1000, 0x200);
        thread = p2;
    }
    mThread = (sead::DelegateThread*)thread;
    vcall<void>(thread, 0x14);
}

void freeGraphicsMemory(s32 area, s32 aim, s32 id, void* memory)
{
    sead::GfxMemoryMgrCtr* sGfxMemoryMgr2 = sGfxMemoryMgr;
    vcall<void>(sGfxMemoryMgr2, 0x8, area, aim, id, (s32)memory);
}

void onCmdlistDone(s32 a0)
{
    sead::GameFrameworkCtrStereo* sGameFramework2 = sGameFramework;
    sGameFramework2->onCommandListDone_();
}

void* allocGraphicsMemory(s32 area, s32 aim, s32 id, u32 size)
{
    sead::GfxMemoryMgrCtr* sGfxMemoryMgr2 = sGfxMemoryMgr;
    return (void*)vcall<s32>(sGfxMemoryMgr2, 0x4, area, aim, id, size);
}

void al::CommandListCacheBuffer::allocate(u32 size)
{
    mMemory = sead::allocFromCurrentHeap(size, 16);
}
