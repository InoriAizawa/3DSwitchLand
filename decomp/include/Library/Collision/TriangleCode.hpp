#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_00255634;
namespace al { class ByamlIter; }
namespace al { class KeyPoseKeeper; }
namespace al { class Triangle; }

// 0x6c bytes, as far as is known
struct S_00255634
{
    sead::Vector3f unk0; // 0
    sead::Vector3f unkC; // C
    f32 unk18; // 18
    f32 unk1C; // 1C
    sead::Vector3f unk20; // 20
    sead::Vector3f unk2C; // 2C
    u8 unk38[0x4];
    sead::Matrix34f unk3C; // 3C
};

namespace al { s32 getTriangleSoundCode(const al::Triangle& triangle); } // 00255510
namespace al { s32 getSoundCode(const al::Triangle& triangle); } // 00255514
namespace al { s32 getFloorCode(const al::Triangle& triangle); } // 002555A4
namespace al { void verticalizeDir(sead::Vector3f* dir, const sead::Vector3f& vertical, const sead::Vector3f& defaultDir); } // 00255634
namespace al { al::ByamlIter* getNextKeyPlacementInfo(al::KeyPoseKeeper* keeper); } // 00255660
