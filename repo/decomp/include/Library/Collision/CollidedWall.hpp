#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class PlayerBindPuppet;
struct S_00265EDC;
struct S_00265EDC_0;
namespace al { class LiveActor; }

// 0x4 bytes, as far as is known
struct S_00265EDC
{
    S_00265EDC_0* unk0; // 0
};

// 0x30 bytes, as far as is known
struct S_00265EDC_0
{
    u8 unk0[0x2c];
    s32 unk2C; // 2C
};

namespace al { sead::Vector3f* getCollidedWallNormal(al::LiveActor* actor); } // 00265EC4
namespace al { sead::Vector3f* getCollidedWallPos(al::LiveActor* actor); } // 00265ED0
namespace rp { void movePuppetInAirNoGround(PlayerBindPuppet* puppet); } // 00265EDC
namespace al { s32 getPlayingBgmKeyNumber(); } // 00265EFC
namespace rp { void createBlockRailHolder(); } // 00265F10
