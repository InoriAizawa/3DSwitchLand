#include "Library/Nw/SoundHeap.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nw::snd::SoundHeap::disposeCallback(void* address, u32 size, s32 callbackArg)
{
    nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
    void* command = instance->allocCommand(6);
    field<s32>(command, 0xC) = instance->mWriteIndex;
    field<u8>(command, 0x4) = 0x2F;
    field<s32>(command, 0x10) = (s32)address;
    field<s32>(command, 0x14) = size;
    instance->pushCommand(command);
}
