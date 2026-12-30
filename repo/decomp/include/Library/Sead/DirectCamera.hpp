#pragma once

#include "Library/Sead/PrimitiveRendererCtr.hpp"
#include "Math/Vector.hpp"

namespace sead { class DirectCamera; }

// 0x64 bytes, as far as is known
class sead::DirectCamera : public sead::Camera
{
public:
    virtual void doUpdateMatrix(sead::Matrix34f* out); // 0036DE70 v04

    sead::Matrix34f mDirectMatrix; // 34
};
