#pragma once

#include "Library/Sound/SoundPosition3D.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"

namespace al { class SoundPosition3DTransPtr; }

// Follows a position.
// 0x8 bytes
class al::SoundPosition3DTransPtr : public al::SoundPosition3D
{
public:
    SEAD_RTTI_OVERRIDE(al::SoundPosition3DTransPtr, al::SoundPosition3D);
    SoundPosition3DTransPtr(sead::Vector3f* transPtr); // 001E30E4
    virtual void update(); // 001E30E0 v0C
    virtual sead::Vector3f* getTransPtr(); // 0033609C v10

    sead::Vector3f* mTransPtr; // 4
};
