#pragma once

#include "Library/Nw/BlendOperationRgbaColor.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

namespace sead { class PrimitiveQuadArg; }
namespace sead { class PrimitiveUvArg; }

// 0x38 bytes, as far as is known
class sead::PrimitiveQuadArg
{
public:
    void setColorVertical(const sead::Color4f& topColor, const sead::Color4f& bottomColor); // 002DF860

    sead::Vector3f mCenter; // 0
    sead::Vector2f mSize; // C
    sead::Color4f mStartColor; // 14
    sead::Color4f mEndColor; // 24
    bool mIsHorizontal; // 34
    u8 unk35[0x3];
};

// 0x10 bytes, as far as is known
class sead::PrimitiveUvArg
{
public:
    sead::Vector2f mOffset; // 0
    sead::Vector2f mSize; // 8
};
