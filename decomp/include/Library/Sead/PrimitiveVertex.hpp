#pragma once

#include "Library/Nw/BlendOperationRgbaColor.hpp"
#include "Math/Vector.hpp"

namespace sead { class PrimitiveVertex; }

// 0x24 bytes, as far as is known
class sead::PrimitiveVertex
{
public:
    PrimitiveVertex(); // 002E226C

    sead::Vector3f mPosition; // 0
    sead::Vector2f mTexCoord; // C
    sead::Color4f mColorRate; // 14
};
