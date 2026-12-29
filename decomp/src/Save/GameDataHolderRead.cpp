#include "Save/GameDataHolderRead.hpp"

#include "Layout/FileInfo.hpp"
#include "Library/Math/RumbleCalculator.hpp"
#include "Library/Sead/RamReadStream.hpp"
#include "Library/Sead/Stream.hpp"
#include "Library/Sead/sead__RamWriteStream.hpp"
#include "Raw.hpp"
#include "Save/GameDataCommonWrite.hpp"
#include "Save/GameDataFileRead.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "System/Heap.hpp"
#include "System/MysteryBoxStreetPassWriteMessage.hpp"
#include "Types.hpp"

void rp::copyGameDataFile(s32 srcFileIndex, s32 dstFileIndex)
{
    s32 stream[8];
    GameDataHolder* gameDataHolder = getGameDataHolder();
    new (stream) sead::RamWriteStream(al::getSaveDataBuffer(), 0x4800, 0);
    gameDataHolder->mFiles[srcFileIndex].write((sead::Stream*)stream);
    ((sead::Stream*)stream)->rewind();
    gameDataHolder->mFiles[dstFileIndex].read((sead::Stream*)stream);
    field<s32>(stream, 0x0) = (s32)data_003D9C0C;
    field<s32>(stream, 0x0) = (s32)data_003D95CC;
    ((sead::Stream*)stream)->flush();
}

void GameDataHolder::read()
{
    s32 stream[8];
    new (stream) sead::RamReadStream(al::getSaveDataBuffer(), 0x4800, 0);
    mCommonData->read((sead::Stream*)stream);
    for (s32 i = 0; i < 3; i++) {
        mFiles[i].read((sead::Stream*)stream);
    }
}
