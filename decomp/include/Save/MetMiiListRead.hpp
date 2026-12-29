#pragma once

#include "Layout/FileInfo.hpp"
#include "Library/Cfl/CflCharInfo.hpp"
#include "Types.hpp"

class HiddenMiiReader;
class MetMiiList;
struct S_0014E654_4;
struct S_0014E654_4_0;
struct S_0014E654_8;
struct S_0014E654_8_0;
namespace sead { class RamReadStream; }
namespace sead { class Stream; }

// 0x44 bytes, as far as is known
struct S_0014E654_4_0
{
    u8 unk0[0x40];
    s32 unk40; // 40
};

// 0x18 bytes, as far as is known
struct S_0014E654_8_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// The last 128 Miis met on StreetPass, and how often each save file has seen them.
// 0x690 bytes, as far as is known
class MetMiiList
{
public:
    MetMiiList(); // 0014E7A8
    void read(sead::RamReadStream* stream); // 0014E654
    s32 update(HiddenMiiReader* reader); // 0014E270
    s32 getNum(); // 0014E694
    s32 getMetCount(s32 index); // 0014E77C
    void addMetCount(s32 index); // 0014E710
    cfl::CreateID* getCreateID(s32 index); // 00327E08
    bool isNew(s32 index); // 00327E58
    void clearFile(s32 fileIndex); // 0014E224
    void copyFile(s32 fromFileIndex, s32 toFileIndex); // 0014E1CC
    void write(sead::Stream* stream); // 00327E18
    void clear(); // 002644C0

    sead::DateTime mUpdateTime; // 0
    u8 mMetCounts[384]; // 8
    cfl::CreateID mCreateIDs[128]; // 188
    s32 mNewNum; // 688
    u8 unk68C[0x4];
};

// 0x4 bytes, as far as is known
struct S_0014E654_4
{
    S_0014E654_4_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0014E654_8
{
    S_0014E654_8_0* unk0; // 0
};
