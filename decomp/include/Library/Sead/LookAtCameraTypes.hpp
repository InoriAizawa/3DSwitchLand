#pragma once

#include "Library/Sead/PrimitiveRendererCtr.hpp"
#include "Math/Vector.hpp"

namespace sead { class LookAtCamera; }

// 0x58 bytes
class sead::LookAtCamera : public sead::Camera
{
public:
    LookAtCamera(); // 00265D90
    virtual void doUpdateMatrix(sead::Matrix34f* out); // 0036DE80 v04

    sead::Vector3f mPos; // 34
    sead::Vector3f mAt; // 40
    sead::Vector3f mUp; // 4C
};
