#include "Library/Cfl/CflDefaultMii.hpp"

#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Cfl/CflDatabase.hpp"
#include "Library/Cfl/CflWrap.hpp"
#include "Library/Cfl/FileFunctionTable.hpp"
#include "Library/Cfl/MiiDataOfficial.hpp"
#include "Types.hpp"

extern u8 data_003A78A4[];
extern cfl::FileFunctionTable sCflFsFileFunctions;

// Made from the Wii's data for the same six Miis.
void cfl::makeDefaultMii(cfl::MiiDataOfficial* data, s32 index)
{
    cfl::CharInfo charInfo;
    cfl::RflMiiData rflMiiData;
    s32 v = index * 9;
    cfl::swapRflMiiEndian(&rflMiiData, (cfl::RflMiiData*)(v * 6 + (s32)data_003A78A4), 0x36);
    cfl::convertRflMii(&charInfo, &rflMiiData, NULL);
    charInfo.mVersion = 3;
    charInfo.mIsCopyable = 1;
    charInfo.mBirthPlatform = 3;
    cfl::packCharInfo(data, NULL, &charInfo, false);
}

s32 cfl::getFileAccessorTable()
{
    return (s32)&sCflFsFileFunctions;
}
