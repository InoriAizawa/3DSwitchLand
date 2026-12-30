#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_00260C68;
namespace al { class ByamlIter; }
namespace al { class Rail; }
namespace al { class RailKeeper; }
namespace al { class RailRider; }

// 0xc bytes, as far as is known
struct S_00260C68
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
class al::RailKeeper
{
public:
    RailKeeper(const al::ByamlIter& iter); // 001BCA6C
    bool isExistRail(); // 0032F610
    f32 calcNearestCoord(const sead::Vector3f& position); // 00260E50

    al::Rail* mRail; // 0
    al::RailRider* mRailRider; // 4
    s8 unk8; // 8
    u8 unk9[0x3];
};

namespace al { void calcCameraUp(sead::Vector3f* outUp, const sead::Vector3f& position, const sead::Vector3f& lookAt); } // 00260C68
namespace al { bool isCameraStarted(); } // 00260D3C
namespace al { void calcCameraPos(sead::Vector3f* outPos, const sead::Vector3f& lookAt, f32 distance, f32 angleV, f32 angleH); } // 00260D50
