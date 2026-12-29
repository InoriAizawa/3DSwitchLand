#pragma once

#include "Library/Sound/SoundPosition3DMtx.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"

namespace al { class SoundPosition3DMtxPtr; }

// Follows a matrix.
// 0x14 bytes
class al::SoundPosition3DMtxPtr : public al::SoundPosition3DMtx
{
public:
    SEAD_RTTI_OVERRIDE(al::SoundPosition3DMtxPtr, al::SoundPosition3DMtx);
    SoundPosition3DMtxPtr(sead::Matrix34f* mtxPtr); // 001E3078
    virtual void update(); // 001E3058 v0C
    virtual sead::Vector3f* getTransPtr(); // 0033603C v10
    virtual sead::Matrix34f* getMtxPtr(); // 00336034 v18
    virtual sead::Matrix34f* getMtx(); // 00336090 v1C

    sead::Matrix34f* mMtxPtr; // 4
    sead::Vector3f mTrans; // 8
};
