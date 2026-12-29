#pragma once

#include "Library/Nw/SoundArchiveInfo.hpp"
#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class AdshrCurve; } } }
namespace nw { namespace snd { namespace internal { class WaveSoundFileNote; } } }

// 0x8 bytes, as far as is known
class nw::snd::internal::WaveSoundFileNote
{
public:
    nw::snd::internal::AdshrCurve* getAdshrCurve(); // 0033E7D8
    s32 getOriginalKey(); // 0033E818
    s32 getSurroundPan(); // 0033E840
    s32 getPan(); // 0033E868
    f32 getPitch(); // 0033E890
    s32 getVolume(); // 0033E900

    s32 mWaveIdIndex; // 0
    nw::snd::internal::OptionalParameters mOptions; // 4
};
