#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class ByamlIter; }
namespace al { class CameraVelocityOffsetter; }

// Moves the view ahead of the player, along one axis or two, by 4 a frame.
// 0x1c bytes, as far as is known
class al::CameraVelocityOffsetter
{
public:
    CameraVelocityOffsetter(); // 001A699C
    void update(sead::Vector3f* position, sead::Vector3f* lookAt, const sead::Vector3f& sideDir); // 001A67E8
    void load(const al::ByamlIter& iter); // 001A68E8
    void updateAxisTwo(sead::Vector3f* position, sead::Vector3f* lookAt, const sead::Vector3f& sideDir); // 001A6668

    f32 mMaxOffset; // 0
    f32 mOffset; // 4
    sead::Vector2f mMaxOffsetAxisTwo; // 8
    sead::Vector2f mOffsetAxisTwo; // 10
    bool mIsAxisTwo; // 18
    u8 unk19[0x3];
};
