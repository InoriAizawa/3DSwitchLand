#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class PlayerProperty;

// 0x24 bytes
class PlayerMoveDistance
{
public:
    PlayerMoveDistance(PlayerProperty* property); // 00175408
    virtual sead::Vector3f& getMoveDistance(); // 00329DDC v00
    void update(); // 00175388

    PlayerProperty* mProperty; // 4
    sead::Vector3f mPosition; // 8
    sead::Vector3f mMoveDistance; // 14
    bool mIsReset; // 20
    u8 unk21[0x3];
};
