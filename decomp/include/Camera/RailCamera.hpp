#pragma once

#include "Library/Camera/Camera.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

class RailCamera;
struct S_C_003C9DC0_4C;
struct S_C_003C9DC0_74;
namespace al { class ByamlIter; }
namespace al { class Rail; }
namespace al { class RailKeeper; }
namespace al { class RailRider; }

// 0x4 bytes, as far as is known
struct S_C_003C9DC0_74
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
struct S_C_003C9DC0_4C
{
    al::Rail* unk0; // 0
    al::RailRider* unk4; // 4
};

// Moves along a rail: at the rail's own speed, or at the rail point nearest to the player.
// 0x78 bytes
class RailCamera : public al::Camera
{
public:
    RailCamera(const char* name); // 00159C50
    virtual void load(al::ByamlIter* iter); // 00159B58 v00
    virtual void loadRail(const al::ByamlIter& rails); // 00159B34 v04
    virtual void v3(); // 00159828 v0C
    virtual void calc(); // 001598C4 v18
    virtual void v7(); // 00159610 v1C
    void calcNearestRailPos(sead::Vector3f* outPos); // 00159674

    al::RailKeeper* mRailKeeper; // 4C
    s32 mRailId; // 50
    f32 mSpeed; // 54
    f32 mDistance; // 58
    f32 mAngleV; // 5C
    f32 mAngleH; // 60
    f32 mUpOffset; // 64
    f32 mSideOffset; // 68
    f32 mSideDegree; // 6C
    bool mIsCalcStartPosUseLookAtPos; // 70
    bool mIsShakeBeforeStart; // 71
    u8 unk72[0x2];
    s32 mShakeStep; // 74
};

namespace al { sead::Vector3f& getCurrentLookAtPos(); } // 001492B8
