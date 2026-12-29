#pragma once

#include "Types.hpp"

struct S_001F7718;
struct S_001F7718__;
namespace nn { namespace os { class LightEvent; } }
namespace nn { namespace os { class Tick; } }
namespace nn { namespace snd { class AdpcmContext; } }

// 0x4 bytes, as far as is known
struct S_001F7718
{
    u8 unk0; // 0
    u8 unk1[0x3];
};

// 0x30 bytes, as far as is known
struct S_001F7718__
{
    u8 unk0[0x20];
    u16* unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
};

namespace nn { namespace snd { void waitForDspSync(nn::os::Tick* outTick); } } // 001F7580
namespace nn { namespace snd { void waitForDspSync(); } } // 001F7660
namespace nn { namespace snd { void decodeAdpcm(u8* data, s16* outSamples, s16* coefs, nn::snd::AdpcmContext* context, s32 sampleNum); } } // 001F7718

extern bool sIsSndSleeping;
extern bool sIsSndSleepRequested;
extern bool sIsSndParameterSent;
extern nn::os::LightEvent sSndWakeUpEvent;
