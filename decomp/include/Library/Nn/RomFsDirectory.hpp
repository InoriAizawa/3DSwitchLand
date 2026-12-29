#pragma once

#include "Library/Nn/RomFsArchiveBase.hpp"
#include "Types.hpp"

struct S_C_003D7D38_4;
namespace nn { namespace fs { class RomFsDirectory; } }

// 0x58 bytes, as far as is known
struct S_C_003D7D38_4
{
    u8 unk0[0x8];
    nn::fs::RomFsTables unk8; // 8
};

// An open directory inside a RomFS image.
// 0x10 bytes, as far as is known
class nn::fs::RomFsDirectory
{
public:
    virtual s32 read(s32* outNum, nn::fs::DirectoryEntry* entries, s32 num); // 001ECF98 v00
    virtual void destroy(); // 001ECF6C v04
    virtual void close(); // 001ED2B8 v08

    nn::fs::RomFsArchiveBase* mArchive; // 4
    s32 mNextDirectory; // 8
    s32 mNextFile; // C
};
