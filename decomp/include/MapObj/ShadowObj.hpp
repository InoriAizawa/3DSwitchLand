#pragma once

#include "Library/Shadow/ShadowShapeType.hpp"
#include "Library/Shadow/ShadowVolume.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

class ShadowObj;
namespace al { class ActorInitInfo; }
namespace al { class ShadowMaskInfo; }

// mShapeType: 3 a cone, 5 a sphere, 6 a cylinder, 7 a cube, 8 a block, 9 the model in mArchivePath.
// 0x40 bytes, as far as is known
class al::ShadowMaskInfo
{
public:
    ShadowMaskInfo(); // 00240914

    ShadowShapeType mShapeType; // 0
    sead::Vector3f mSize; // 4
    sead::Vector3f mOffset; // 10
    sead::Vector3f mRotateDegree; // 1C
    f32 mDropLength; // 28
    const char* mShadowName; // 2C
    const char* mArchivePath; // 30
    sead::Matrix34f* mBaseMtx; // 34
    sead::Vector3f* mTransPtr; // 38
    sead::Vector3f* mScalePtr; // 3C
};

// A shadow placed by the stage file, with its shape in Arg0 and its size in Arg1 to Arg3.
// 0xc4 bytes
class ShadowObj : public al::ShadowVolume
{
public:
    ShadowObj(const char* name); // 001EC3B4
    virtual void init(const al::ActorInitInfo& info); // 001EC194 v04
    virtual void control(); // 001D98C0 v4C

};
