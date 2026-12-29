#pragma once

#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

struct S_001E5BDC;
struct S_001E5BDC_;
struct S_001E5BDC__;
struct S_001E5C8C;
struct S_001E5C8C_;
namespace al { class ActorInitInfo; }
namespace al { class JointLookAtController; }
namespace al { class LiveActor; }
namespace al { class ShadowMask; }

// 0xc bytes, as far as is known
struct S_001E5BDC
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_001E5BDC_
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_001E5BDC__
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_001E5C8C
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_001E5C8C_
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

namespace al { void appendJointLookAt(al::JointLookAtController* controller, al::LiveActor* actor, const char* jointName, sead::Vector2f* rangeYaw, f32 rate, sead::Vector2f* rangePitch, sead::Vector3f* jointFront, sead::Vector3f* jointUp); } // 001E5B84
namespace al { al::ShadowMask* createShadowMaskCone(const char* name, const al::ActorInitInfo& info, sead::Vector3f* size, sead::Matrix34f* baseMtx, f32 dropLength, sead::Vector3f* transPtr, sead::Vector3f* scalePtr, sead::Vector3f* offset, sead::Vector3f* rotateDegree); } // 001E5BDC
namespace al { al::ShadowMask* createShadowMaskCube(const char* name, const al::ActorInitInfo& info, sead::Matrix34f* baseMtx, sead::Vector3f* transPtr, f32 sizeX, f32 sizeZ, f32 sizeY, f32 dropLength, sead::Vector3f* scalePtr, sead::Vector3f* offset, sead::Vector3f* rotateDegree); } // 001E5C8C
