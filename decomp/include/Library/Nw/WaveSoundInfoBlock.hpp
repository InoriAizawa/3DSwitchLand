#pragma once

#include "Types.hpp"

struct S_0033E540;
namespace nw { namespace snd { namespace internal { class WaveSoundData; } } }
namespace nw { namespace snd { namespace internal { class WaveSoundInfoBlock; } } }

// 0x14 bytes, as far as is known
struct S_0033E540
{
    u8 unk0[0x4];
    S_0033E540* unk4; // 4
    u8 unk8[0x8];
    u16 unk10; // 10
    u8 unk12[0x2];
};

// 0x10 bytes, as far as is known
class nw::snd::internal::WaveSoundInfoBlock
{
public:
    nw::snd::internal::WaveSoundData* getWaveSoundData(u32 index); // 0033E5B0
    void* getWaveIdTable(); // 0033E5A4

    u8 unk0[0x4];
    s32 mWaveIdTableOffset; // 4
    u8 unk8[0x4];
    s32 mWaveSoundTableOffset; // C
};

namespace nw { namespace snd { namespace internal { void* getWaveSoundInfoBlock(void* waveSoundFile); } } } // 0033E540
