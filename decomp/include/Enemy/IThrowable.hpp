#pragma once

#include "Math/Vector.hpp"

// 0x4 bytes, as far as is known
class IThrowable
{
public:
    virtual bool isEnableThrow() = 0; // v00
    virtual void startThrow(const sead::Vector3f& trans, const sead::Quatf& quat, const sead::Vector3f& velocity) = 0; // v04
    virtual void hold(sead::Matrix34f* holdMtx, sead::Vector3f* holdOffset) {} // v08
    virtual void startThrow(const sead::Vector3f& velocity) {} // v0C

};
