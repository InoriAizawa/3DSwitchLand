#pragma once

#include "Library/Sound/SoundEmitter3D.hpp"
#include "Math/Vector.hpp"

namespace al { class SoundEmitter3DRect; }
namespace al { class SoundPosition3DMtx; }
namespace al { class SoundRect; }

// 0x5c bytes
class al::SoundEmitter3DRect : public al::SoundEmitter3D
{
public:
    SoundEmitter3DRect(al::SoundPosition3DMtx* position, al::SoundRect* rect); // 001E2514
    virtual void initShape(); // 001E2510 v20
    virtual void updateShape(); // 001E24D4 v24
    virtual sead::Vector3f* calcEmitPosition(const sead::Vector3f& listenerPosition); // 001E242C v28

    al::SoundPosition3DMtx* mMtxPosition; // 18
    al::SoundRect* mRect; // 1C
    sead::Vector3f mEmitPosition; // 20
    sead::Matrix34f mInvMtx; // 2C
};
