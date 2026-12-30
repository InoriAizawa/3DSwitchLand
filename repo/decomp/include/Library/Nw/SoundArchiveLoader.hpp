#pragma once

#include "Types.hpp"

struct S_00229994_0;
struct S_00229994__0;
struct S_00229AE8_;
struct S_00229B80_0;
struct S_0022A1B4_0;
namespace nw { namespace snd { class SoundMemoryAllocatable; } }
namespace nw { namespace snd { namespace internal { class WaveArchiveFileReader; } } }
namespace nw { namespace ut { class BinaryFileHeader; } }

// 0xc bytes, as far as is known
struct S_00229994_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x14 bytes, as far as is known
struct S_00229994__0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0xc bytes, as far as is known
struct S_00229AE8_
{
    nw::ut::BinaryFileHeader* unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// What gives out memory for sound data, a PlayerHeap for one; slot 8 allocates.
// 0x4 bytes, as far as is known
class nw::snd::SoundMemoryAllocatable
{
public:
    S_0022A1B4_0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_0022A1B4_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// Reads a wave archive (CWAR); one whose waves are loaded one by one has a table of their addresses behind its header.
// 0xc bytes, as far as is known
class nw::snd::internal::WaveArchiveFileReader
{
public:
    WaveArchiveFileReader(void* waveArchiveFile, bool isIndividual); // 0022ACB4
    void* setWaveAddress(s32 index, void* address); // 0022AC88
    void* getWaveAddress(s32 index); // 00229E44
    void clearWaveAddressTable(); // 002C1608
    bool hasWaveAddressTable(); // 0033FE8C
    u32 getWaveSize(s32 index); // 0033FE74
    s32 getWaveOffset(s32 index); // 0033FEB8

    void* mFile; // 0
    s32* mInfoBlockBody; // 4
    void** mWaveAddressTable; // 8
};

// 0xc bytes, as far as is known
struct S_00229B80_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

namespace nw { namespace snd { namespace internal { s32 getWaveArchiveFileBlockOffset(void* waveArchiveFile); } } } // 00229B50

extern u8 sWaveAddressTableSignature[4];
