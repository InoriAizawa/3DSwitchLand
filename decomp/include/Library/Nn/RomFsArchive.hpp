#pragma once

#include "Library/Nn/RomFsArchiveBase.hpp"
#include "Library/Nw/TextureImage.hpp"
#include "Types.hpp"

struct S_C_003D7E14_34;
namespace nn { namespace fnd { class UnitHeap; } }
namespace nn { namespace fs { class RomFsArchive; } }
namespace nn { namespace fs { class ServerFile; } }
namespace nngx { class RenderBuffer; }

// 0x48 bytes, as far as is known
class nngx::RenderBuffer
{
public:
    nngx::TextureImage mImage; // 0
    nngx::RenderBuffer* mNext; // 44
};

// 0x4 bytes, as far as is known
struct S_C_003D7E14_34
{
    u8 unk0[0x2];
    u16 unk2; // 2
};

// The files inside a RomFS image, found by the hash tables at its start.
// 0x118 bytes, as far as is known
class nn::fs::RomFsArchive : public nn::fs::RomFsArchiveBase
{
public:
    RomFsArchive(); // 0028C07C
    virtual void destroy(); // 001EDC98 v28
    virtual ~RomFsArchive() {} // v2C
    s32 initialize(nn::fs::ServerFile* storage, s32 maxFileNum, s32 maxDirectoryNum, void* buffer, u32 bufferSize, bool usesCache); // 0028BC84
    static nn::fs::RomFsArchive* allocate(); // 0028C148

};

extern nn::fnd::UnitHeap* sRomFsArchiveHeap;
