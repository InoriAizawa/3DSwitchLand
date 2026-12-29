#pragma once

#include "Camera/CameraShakeType.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Types.hpp"

class CameraShakeParam;
class CameraShaker;
struct S_00136360_0;
namespace sead { class PerspectiveProjection; }

// 0x10 bytes, as far as is known
struct S_00136360_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
    s32 unkC; // C
};

// Shakes the picture by moving the projection's offset; one of six kinds, each with its length, number of swings and strength.
// 0x18 bytes
class CameraShaker : public al::ISceneObj
{
public:
    CameraShaker(sead::PerspectiveProjection* projection); // 00136360
    void update(); // 00136200
    void startWeak(); // 001362FC
    void startMiddle(); // 0013607C

    sead::PerspectiveProjection* mProjection; // 4
    s32 mStep; // 8
    f32 mOffsetX; // C
    f32 mOffsetY; // 10
    CameraShakeType mType; // 14
};

extern CameraShakeParam sCameraShakeParams[6];
