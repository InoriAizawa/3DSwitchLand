#pragma once

#include "Library/Sead/Projection.hpp"
#include "Types.hpp"

namespace sead { class Matrix44f; }
namespace sead { class OrthoProjection; }
namespace sead { class Viewport; }

// 0xac bytes, as far as is known
class sead::OrthoProjection : public sead::Projection
{
public:
    OrthoProjection(f32 near, f32 far, const sead::Viewport& viewport); // 00225300
    virtual s32 getProjectionType(); // 0036E590 v04
    virtual void updateMatrix(sead::Matrix44f* out); // 0036E4C4 v08
    virtual s32 vf10() { return 0; } // never called: not in the game, v10

    f32 mNear; // 94
    f32 mFar; // 98
    f32 mTop; // 9C
    f32 mBottom; // A0
    f32 mLeft; // A4
    f32 mRight; // A8
};
