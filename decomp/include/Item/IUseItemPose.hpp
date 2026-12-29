#pragma once

#include "Math/Vector.hpp"

// 0x4 bytes, as far as is known
class IUseItemPose
{
public:
    virtual sead::Quatf& getItemQuat() = 0; // v00
    virtual sead::Vector3f& getItemTrans() = 0; // v04

};
