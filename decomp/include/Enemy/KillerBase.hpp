#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class KillerGenerator;

// 0x94 bytes, as far as is known
class KillerBase : public al::MapObjActor
{
public:
    KillerBase(const sead::SafeString& name); // 00279C04
    virtual bool appearFromGenerator() = 0; // v60
    void setInitFront(const sead::Vector3f& front); // 0011CAB4
    void setInitTrans(const sead::Vector3f& trans); // 0011CB5C

    KillerGenerator* mGenerator; // 60
    sead::Vector3f mInitTrans; // 64
    sead::Vector3f mInitFront; // 70
    s32 mPrepareStep; // 7C
    s32 mShakeStep; // 80
    s32 mShotWaitStep; // 84
    s32 mLifeStep; // 88
    f32 mSpeed; // 8C
    bool mIsCollide; // 90
    u8 unk91[0x3];
};
