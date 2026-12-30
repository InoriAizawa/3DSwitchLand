#pragma once

#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

namespace nw { namespace gfx { class ResPerspectiveProjectionUpdater; } }
namespace sead { class Matrix33f; }
namespace sead { class Matrix44f; }
namespace sead { class Vector4f; }

// 0x40 bytes, as far as is known
class sead::Matrix44f
{
public:
    void copy(const sead::Matrix44f& other); // 0027C1BC
    void setFromMatrix34(const sead::Matrix34f& matrix, const sead::Vector4f& lastRow); // 0027C1CC
    void setMultiply(const sead::Matrix44f& a, const sead::Matrix44f& b); // 0027C8F8
    void swapXYRows(); // 00222488
    void setRotationTranslation(const sead::Matrix33f& rotation, const sead::Vector3f& translation, const sead::Vector4f& lastRow); // 0027C1DC
    void transpose(); // 0027CA28
    void setTranspose(const sead::Matrix44f& matrix); // 0027CA60
    void makeZero(); // 0027CAAC
    void makeIdentity(); // 0027CAD4

    f32 m[16]; // 0
};

// 0x14 bytes, as far as is known
class nw::gfx::ResPerspectiveProjectionUpdater
{
public:
    u32 mTypeInfo; // 0
    f32 mNear; // 4
    f32 mFar; // 8
    f32 mAspectRatio; // C
    f32 mFovy; // 10
};
