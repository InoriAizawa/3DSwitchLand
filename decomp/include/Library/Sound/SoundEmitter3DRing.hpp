#pragma once

#include "Library/Sound/SoundEmitter3D.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class SoundEmitter3DRing; }
namespace al { class SoundPosition3DMtx; }

// 0x5c bytes
class al::SoundEmitter3DRing : public al::SoundEmitter3D
{
public:
    SoundEmitter3DRing(al::SoundPosition3DMtx* position, f32* radius); // 001D7884
    virtual void initShape(); // 001D7880 v20
    virtual void updateShape(); // 001D7844 v24
    virtual sead::Vector3f* calcEmitPosition(const sead::Vector3f& listenerPosition); // 001D778C v28

    al::SoundPosition3DMtx* mMtxPosition; // 18
    f32* mRadius; // 1C
    sead::Vector3f mEmitPosition; // 20
    sead::Matrix34f mInvMtx; // 2C
};
