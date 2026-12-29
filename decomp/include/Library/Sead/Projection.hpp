#pragma once

#include "Library/Nw/Matrix44f.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

namespace sead { class Projection; }
namespace sead { class Viewport; }

// 0x94 bytes, as far as is known
class sead::Projection
{
public:
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 getProjectionType() = 0; // v04
    virtual void updateMatrix(sead::Matrix44f* out) = 0; // v08
    virtual void updateDeviceMatrix(sead::Matrix44f* out, const sead::Matrix44f& matrix, s32 posture); // 0036DB84 v0C
    virtual s32 vf10() = 0; // v10
    sead::Matrix44f* getDeviceProjectionMatrix(); // 00277044
    void cameraPosToScreenPos(sead::Vector2f* out, const sead::Vector3f& cameraPos, const sead::Viewport& viewport); // 0021795C
    void doCameraPosToScreenPos(sead::Vector3f* out, const sead::Vector3f& cameraPos); // 0036DA68
    sead::Matrix44f* getProjectionMatrix(); // 0024DD8C

    bool mIsDirty; // 4
    bool mIsDeviceDirty; // 5
    u8 unk6[0x2];
    sead::Matrix44f mMatrix; // 8
    sead::Matrix44f mDeviceMatrix; // 48
    u8 mDevicePosture; // 88
    u8 unk89[0x3];
    f32 mDeviceZScale; // 8C
    f32 mDeviceZOffset; // 90
};
