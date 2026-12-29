#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

// Takes a wall in any direction.
// 0x4 bytes, as far as is known
class PlayerWallNoFilter
{
public:
    bool isPass(const sead::Vector3f& normal); // 0032C778

    u8 unk0[0x4];
};
