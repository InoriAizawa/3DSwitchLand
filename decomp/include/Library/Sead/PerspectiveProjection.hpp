#pragma once

#include "Library/Sead/Projection.hpp"
#include "Types.hpp"

namespace sead { class Matrix44f; }
namespace sead { class PerspectiveProjection; }

// 0xb8 bytes
class sead::PerspectiveProjection : public sead::Projection
{
public:
    PerspectiveProjection(); // 00265A94
    virtual s32 getProjectionType(); // 0036E8D4 v04
    virtual void updateMatrix(sead::Matrix44f* out); // 0036E7C8 v08
    void set(f32 near, f32 far, f32 fovy, f32 aspect); // 00265BC0
    virtual s32 vf10() { return 0; } // never called: not in the game, v10

    f32 mNear; // 94
    f32 mFar; // 98
    f32 mFovy; // 9C
    f32 mFovySin; // A0
    f32 mFovyCos; // A4
    f32 mFovyTan; // A8
    f32 mAspect; // AC
    f32 mOffsetX; // B0
    f32 mOffsetY; // B4
};

extern f32 sDefaultDeviceZScale;
extern f32 sDefaultDeviceZOffset;
