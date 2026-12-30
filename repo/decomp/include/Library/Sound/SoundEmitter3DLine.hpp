#pragma once

#include "Library/Sound/SoundEmitter3D.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_001D7708_0;
namespace al { class SoundEmitter3DLine; }
namespace al { class SoundPosition3DMtx; }
namespace al { class SoundRect; }

// 0x20 bytes, as far as is known
struct S_001D7708_0
{
    u8 unk0[0x1c];
    s32 unk1C; // 1C
};

// The sides of a flat rectangle that makes a sound, in the coordinates of its matrix.
// 0x10 bytes, as far as is known
class al::SoundRect
{
public:
    f32 mMinX; // 0
    f32 mMinZ; // 4
    f32 mMaxX; // 8
    f32 mMaxZ; // C
};

// 0x48 bytes
class al::SoundEmitter3DLine : public al::SoundEmitter3D
{
public:
    SoundEmitter3DLine(al::SoundPosition3DMtx* position, sead::Vector3f* lineVector); // 001D7708
    virtual void initShape(); // 001D76E8 v20
    virtual void updateShape(); // 001D7678 v24
    virtual sead::Vector3f* calcEmitPosition(const sead::Vector3f& listenerPosition); // 001D7570 v28

    al::SoundPosition3DMtx* mMtxPosition; // 18
    sead::Vector3f* mLineVector; // 1C
    sead::Vector3f mEmitPosition; // 20
    f32 mLength; // 2C
    sead::Vector3f mDirection; // 30
    sead::Vector3f mEndPosition; // 3C
};
