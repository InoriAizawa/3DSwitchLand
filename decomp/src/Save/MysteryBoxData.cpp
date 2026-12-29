#include "Library/Crt/MemoryClear.hpp"
#include "Raw.hpp"
#include "Save/MysteryBoxDataWrite.hpp"
#include "Types.hpp"

void MysteryBoxData::clear()
{
    __aeabi_memclr(this, 0x60);
    mStageType = 0xFF;
    mStarNum = 0;
    mIsAssistBlockUnused = false;
    mIsEmpty = true;
    mIsReceived = false;
    mIsOpened = false;
    field<s32>(this, 0x68) = 0;
    field<s32>(this, 0x6C) = 0;
}

void MysteryBoxData::setOpened()
{
    mIsOpened = true;
}
