#pragma once

#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

class PlayerCollision;
class PlayerProperty;
struct S_002253C0;
class WindowConfirmSingle;
namespace al { class ByamlIter; }
namespace al { class LayoutInitInfo; }

// 0xc bytes, as far as is known
struct S_002253C0
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

namespace al { bool tryGetByamlV3f(sead::Vector3f* out, const al::ByamlIter& iter); } // 002253C0
namespace rp { bool isPlayerVelocityUp(PlayerProperty* property); } // 00225458
namespace rp { bool isPlayerCollidedFloorCode(PlayerCollision* collision, s32 floorCode); } // 00225498
namespace rp { WindowConfirmSingle* createWindowConfirmSingle(const char* name, const char* messageLabel, const al::LayoutInitInfo& info); } // 0022554C

extern u8 data_003B26FC[];
