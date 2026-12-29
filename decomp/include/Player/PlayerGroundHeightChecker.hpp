#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class PlayerArrowChecker;

// 0x10 bytes
class PlayerGroundHeightChecker
{
public:
    PlayerGroundHeightChecker(); // 0018FD14
    virtual bool isExistGround(); // 0032C798 v00
    virtual f32 getHeight(); // 0032C7A0 v04
    void update(const sead::Vector3f& position, const sead::Vector3f& upVec); // 0018FB84

    PlayerArrowChecker* mArrowChecker; // 4
    bool mIsExistGround; // 8
    u8 unk9[0x3];
    f32 mHeight; // C
};
