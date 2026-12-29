#pragma once

#include "Math/Vector.hpp"

// Where the camera is.
// 0x10 bytes
class PlayerCameraPosition
{
public:
    PlayerCameraPosition(); // 0019FC18
    virtual sead::Vector3f& getPosition(); // 0032DD2C v00
    void update(const sead::Matrix34f& cameraPose); // 0019FC00

    sead::Vector3f mPosition; // 4
};
