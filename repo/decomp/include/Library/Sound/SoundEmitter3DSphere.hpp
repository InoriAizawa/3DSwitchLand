#pragma once

#include "Library/Sound/SoundEmitter3D.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class SoundEmitter3DSphere; }
namespace al { class SoundPosition3D; }

// 0x28 bytes
class al::SoundEmitter3DSphere : public al::SoundEmitter3D
{
public:
    SoundEmitter3DSphere(al::SoundPosition3D* position, f32* radius); // 001DCAEC
    virtual void initShape(); // 001DCAE8 v20
    virtual void updateShape(); // 001DCAD8 v24
    virtual sead::Vector3f* calcEmitPosition(const sead::Vector3f& listenerPosition); // 001DCA04 v28

    f32* mRadius; // 18
    sead::Vector3f mEmitPosition; // 1C
};
