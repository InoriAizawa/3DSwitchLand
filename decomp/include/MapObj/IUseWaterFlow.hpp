#pragma once

#include "Math/Vector.hpp"

// 0x4 bytes, as far as is known
class IUseWaterFlow
{
public:
    virtual bool isDead() = 0; // v00
    virtual bool isInFlow(const sead::Vector3f& position) = 0; // v04
    virtual void calcFlow(sead::Vector3f* outFlow, const sead::Vector3f& position) = 0; // v08

};
