#pragma once

#include "Library/Sound/SoundPosition3DMtx.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"

namespace al { class SoundPosition3DOffset; }

// Follows a place that is given in the coordinates of a matrix.
// 0x18 bytes
class al::SoundPosition3DOffset : public al::SoundPosition3DMtx
{
public:
    SEAD_RTTI_OVERRIDE(al::SoundPosition3DOffset, al::SoundPosition3DMtx);
    SoundPosition3DOffset(sead::Matrix34f* mtxPtr, sead::Vector3f* offset); // 001E7048
    virtual void update(); // 001E7038 v0C
    virtual sead::Vector3f* getTransPtr(); // 0033691C v10
    virtual sead::Matrix34f* getMtxPtr(); // 00336914 v18
    virtual sead::Matrix34f* getMtx(); // 00336970 v1C

    sead::Matrix34f* mMtxPtr; // 4
    sead::Vector3f* mOffset; // 8
    sead::Vector3f mTrans; // C
};
