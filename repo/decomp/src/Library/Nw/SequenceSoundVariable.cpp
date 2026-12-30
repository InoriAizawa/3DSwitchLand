#include "Library/Nw/SequenceSound.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nw::snd::internal::SequenceSound::setTempoRatio(f32 ratio)
{
    nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
    void* command = instance->allocCommand(6);
    field<s32>(command, 0xC) = instance->mWriteIndex;
    field<u8>(command, 0x4) = 0xF;
    field<s32>(command, 0x10) = (s32)&mPlayer;
    field<f32>(command, 0x14) = ratio;
    instance->pushCommand(command);
}

void nw::snd::internal::SequenceSound::writeVariable(s32 varNo, s32 value)
{
    nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
    void* command = instance->allocCommand(8);
    field<s32>(command, 0xC) = instance->mWriteIndex;
    field<u8>(command, 0x4) = 0x13;
    field<s32>(command, 0x10) = (s32)&mPlayer;
    field<s32>(command, 0x18) = varNo;
    field<s32>(command, 0x1C) = value;
    instance->pushCommand(command);
}
