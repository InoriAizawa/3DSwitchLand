#pragma once

#include "Raw.hpp"
#include "Types.hpp"

class GameDataFile;
class PlaySession;
struct S_0025BBD8_8;
struct S_0025BBD8_8_3C;

// 0x40 bytes, as far as is known
struct S_0025BBD8_8
{
    u8 unk0[0x3c];
    S_0025BBD8_8_3C* unk3C; // 3C
};

// 0x45 bytes, as far as is known
struct S_0025BBD8_8_3C
{
    u8 unk0[0x44];
    u8 unk44; // 44
};

namespace rp { void onGameDataFlag(const char* name); } // 0025BA50
bool isGameDataFlagOn(const char* name); // 0025BA74
namespace rp { GameDataFile* getGameDataFile(s32 fileIndex); } // 0025BA98
namespace rp { s32 getCurrentBestTime(s32 courseIndex); } // 0025BAC0
PlaySession* getPlaySession(); // 0025BB58
namespace rp { bool isPadTriggerDecide(s32 port); } // 0025BB70
