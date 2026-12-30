#pragma once

#include "Library/Nw/Matrix44f.hpp"
#include "Library/Sead/Projection.hpp"
#include "Types.hpp"

namespace sead { class DirectProjection; }

// 0xd4 bytes, as far as is known
class sead::DirectProjection : public sead::Projection
{
public:
    DirectProjection(); // 00221A5C
    virtual s32 getProjectionType(); // 0036E5DC v04
    virtual void updateMatrix(sead::Matrix44f* out); // 0036E5CC v08
    void setDirectProjectionMatrix(const sead::Matrix44f& mtx, s32 devicePosture); // 00222DCC
    virtual s32 vf10() { return 0; } // never called: not in the game, v10

    sead::Matrix44f mDirectProjectionMatrix; // 94
};
