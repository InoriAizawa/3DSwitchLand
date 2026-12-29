#pragma once

#include "Types.hpp"

class PlayerBindPuppet;
struct S_002CF0D0;
struct S_003287D4;
namespace al { class CameraTicket; }

// 0x8 bytes, as far as is known
struct S_002CF0D0
{
    u8 unk0[0x4];
    S_003287D4* unk4; // 4
};

namespace rp { void updatePuppetTouchDamageFloor(PlayerBindPuppet* puppet); } // 002CF0C4
namespace rp { s32 getDemoAnimCameraFrameMax(al::CameraTicket* ticket); } // 002CF0D0
namespace al { s32 getCameraInterpoleFrame(al::CameraTicket* ticket); } // 002CF0E8
