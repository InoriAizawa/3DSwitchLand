#pragma once

#include "Types.hpp"

struct S_001EE404;
struct S_001EE458;
struct S_C_003D7DC0_0;
namespace nn { namespace fnd { class UnitHeap; } }
namespace nn { namespace fs { class DirectoryEntry; } }
namespace nn { namespace fs { class ServerDirectory; } }

// 0xc bytes, as far as is known
struct S_C_003D7DC0_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_001EE404
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001EE458
{
    s32 unk0; // 0
};

// A directory that the system's file server has opened.
// 0x8 bytes, as far as is known
class nn::fs::ServerDirectory
{
public:
    virtual s32 read(s32* outNum, nn::fs::DirectoryEntry* entries, s32 num); // 001EDBC0 v00
    virtual void destroy(); // 001EDB80 v04
    virtual void close(); // 001EDC0C v08

    s32 mHandle; // 4
};

namespace nn { namespace fs { s32 ipcReadDirectory(s32* directory, s32* outNum, nn::fs::DirectoryEntry* entries, s32 num); } } // 001EE404
namespace nn { namespace fs { s32 ipcCloseDirectory(s32* directory); } } // 001EE458

extern nn::fnd::UnitHeap sServerDirectoryHeap;
