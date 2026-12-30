#pragma once

#include "Types.hpp"

struct S_001E5B2C;
namespace al { class ProjTex1dCtrlFollowTransY; }

// 0x4 bytes, as far as is known
struct S_001E5B2C
{
    f32 unk0; // 0
};

// Lays a 1D texture over an actor's model by height, from a height that follows the actor.
// 0x10 bytes
class al::ProjTex1dCtrlFollowTransY
{
public:
    ProjTex1dCtrlFollowTransY(f32* transYPtr, f32 offset, f32 heightScale); // 001E5B2C
    virtual void update(); // 003366E0 v00
    virtual s32 vf04(); // 003366D8 v04

    f32 mOffset; // 4
    f32 mHeightScale; // 8
    f32* mTransYPtr; // C
};

namespace al { void sendProjTex1dMatrix(f32 offset, f32 heightScale); } // 002D5EF4
