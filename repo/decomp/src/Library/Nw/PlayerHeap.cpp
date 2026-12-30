#include "Library/Nw/PlayerHeap.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Raw.hpp"
#include "Types.hpp"

s32 nw::snd::internal::PlayerHeap::alloc(s32 size)
{
    s32 allocAddress = mAllocAddress;
    if ((u32)mEndAddress < (u32)(size + allocAddress)) return 0;
    mAllocAddress = size + allocAddress + 0x1F & ~0x1F;
    return allocAddress;
}

void nw::snd::internal::PlayerHeap::clear()
{
    nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
    void* command = instance->allocCommand(6);
    field<s32>(command, 0xC) = instance->mWriteIndex;
    field<u8>(command, 0x4) = 0x2F;
    field<s32>(command, 0x10) = mStartAddress;
    field<s32>(command, 0x14) = mAllocAddress - mStartAddress;
    instance->pushCommand(command);
    mAllocAddress = mStartAddress;
}

bool nw::snd::internal::PlayerHeap::create(void* buffer, u32 size)
{
    s32 alignedStart = (s32)((u8*)buffer + 0x1F) & ~0x1F;
    if ((u32)alignedStart > (s32)((u8*)buffer + size)) return false;
    mStartAddress = alignedStart;
    mEndAddress = (s32)((u8*)buffer + size);
    mAllocAddress = alignedStart;
    return true;
}

nw::snd::internal::PlayerHeap::PlayerHeap()
{
    mSound = NULL;
    mSoundPlayer = NULL;
    mStartAddress = 0;
    mEndAddress = 0;
    mAllocAddress = 0;
    mPlayerLink.mNext = NULL;
    mPlayerLink.mPrev = NULL;
}
