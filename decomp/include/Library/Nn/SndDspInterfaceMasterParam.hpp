#pragma once

#include "Types.hpp"

namespace nn { namespace snd { class DspMasterParam; } }

// 0x14 bytes, as far as is known
class nn::snd::DspMasterParam
{
public:
    f32 mMasterVolume; // 0
    f32 mAuxReturnVolumes[2]; // 4
    u8 unkC[0x4];
    u16 mOutputBufferNum; // 10
    u8 unk12[0x2];
};
