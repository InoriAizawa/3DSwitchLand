#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class AreaShape; }

// 0x14 bytes, as far as is known
class al::AreaShape
{
public:
    AreaShape(); // 0024E020
    virtual bool isInVolume(const sead::Vector3f& position) = 0; // v00
    virtual s32 vf04() = 0; // v04
    virtual bool checkArrowCollision(sead::Vector3f* hitPos, const sead::Vector3f& start, const sead::Vector3f& end) = 0; // v08
    bool calcLocalPos(sead::Vector3f* localPos, const sead::Vector3f& worldPos); // 00216D94
    void setScale(const sead::Vector3f& scale); // 001EB928
    bool calcWorldPos(sead::Vector3f* outPos, const sead::Vector3f& localPos); // 00337480

    sead::Matrix34f* mBaseMtx; // 4
    sead::Vector3f mScale; // 8
};
