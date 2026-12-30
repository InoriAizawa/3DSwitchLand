#pragma once

#include "Library/Camera/Camera.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

class RailTowerCamera;
struct S_C_003CECF4_4C;
namespace al { class ByamlIter; }
namespace al { class RailKeeper; }
namespace al { class RailRider; }

// 0x8 bytes, as far as is known
struct S_C_003CECF4_4C
{
    u8 unk0[0x4];
    al::RailRider* unk4; // 4
};

// Looks at a point that moves along a rail, from an offset turned toward the player's side.
// 0x64 bytes
class RailTowerCamera : public al::Camera
{
public:
    RailTowerCamera(const char* name); // 0019418C
    virtual void load(al::ByamlIter* iter); // 00194144 v00
    virtual void loadRail(const al::ByamlIter& rails); // 00194120 v04
    virtual void v3(); // 00193FF0 v0C
    virtual void calc(); // 00194034 v18
    virtual void v7(); // 00193FB4 v1C

    al::RailKeeper* mRailKeeper; // 4C
    s32 mRailId; // 50
    sead::Vector3f mPosOffset; // 54
    f32 mSpeed; // 60
};
