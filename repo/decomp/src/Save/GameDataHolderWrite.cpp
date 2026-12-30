#include "Save/GameDataHolderWrite.hpp"

#include "Layout/FileInfo.hpp"
#include "Library/Math/RumbleCalculator.hpp"
#include "Library/Sead/Stream.hpp"
#include "Library/Sead/sead__RamWriteStream.hpp"
#include "Raw.hpp"
#include "Save/GameDataCommonWrite.hpp"
#include "Save/GameDataFileRead.hpp"
#include "System/Heap.hpp"
#include "System/MysteryBoxStreetPassWriteMessage.hpp"
#include "Types.hpp"

void GameDataHolder::write()
{
    s32 stream[8];
    new (stream) sead::RamWriteStream(al::getSaveDataBuffer(), 0x4800, 0);
    mCommonData->write((sead::Stream*)stream);
    for (s32 i = 0; i < 3; i++) {
        mFiles[i].write((sead::Stream*)stream);
    }
    field<s32>(stream, 0x0) = (s32)data_003D9C0C;
    field<s32>(stream, 0x0) = (s32)data_003D95CC;
    ((sead::Stream*)stream)->flush();
}
