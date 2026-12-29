#pragma once

#include "Types.hpp"

namespace nn { namespace snd { class MixParam; } }

// How loud a voice is on each of the four channels (front left, front right, rear left, rear right) of the three buses.
// 0x30 bytes, as far as is known
class nn::snd::MixParam
{
public:
    f32 mMainBus[4]; // 0
    f32 mAuxBusA[4]; // 10
    f32 mAuxBusB[4]; // 20
};
