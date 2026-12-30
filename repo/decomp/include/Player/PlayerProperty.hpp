#pragma once

#include "Math/Vector.hpp"

// 0x78 bytes, as far as is known
class PlayerProperty
{
public:
    PlayerProperty(); // 00152788
    void setUpVec(const sead::Vector3f& a1); // 0027DCBC
    void setFrontVec(const sead::Vector3f& frontVec); // 0027DCD8
    void setFrontAndFixUp(const sead::Vector3f& front); // 00171F10
    void removeVerticalVelocity(); // 00273054

    sead::Vector3f mPosition; // 0
    sead::Vector3f mFrontVec; // C
    sead::Vector3f mUpVec; // 18
    sead::Vector3f mVelocity; // 24
    sead::Matrix34f mModelLocalMtx; // 30
    sead::Vector3f mGravity; // 60
    sead::Vector3f mOppositeGravity; // 6C
};
