#pragma once

#include "Types.hpp"

struct S_00260B10;
namespace al { class ByamlIter; }
namespace al { class RailKeeper; }

// 0x4 bytes, as far as is known
struct S_00260B10
{
    al::RailKeeper* unk0; // 0
};

namespace al { void initCameraRail(al::RailKeeper** outRailKeeper, f32* speed, bool* isShake, const al::ByamlIter& rails, s32 railId); } // 00260B10
