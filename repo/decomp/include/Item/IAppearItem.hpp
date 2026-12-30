#pragma once

#include "Math/Vector.hpp"

// 0x4 bytes, as far as is known
class IAppearItem
{
public:
    virtual void appearOnSpot(const sead::Vector3f& trans, const sead::Quatf& quat) = 0; // v00
    virtual void appearTakeOut(const sead::Vector3f& trans, const sead::Quatf& quat) = 0; // v04
    virtual void appearPopUpForward(const sead::Vector3f& trans, const sead::Quatf& quat) = 0; // v08
    virtual void appearPopUpAbove(const sead::Vector3f& trans, const sead::Quatf& quat) = 0; // v0C
    virtual void appearPopUpStop(const sead::Vector3f& trans, const sead::Quatf& quat) = 0; // v10

};
