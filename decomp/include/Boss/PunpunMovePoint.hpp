#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class PunpunMovePoint;
class PunpunStateMoveNrvJumpStart;
struct S_00166A5C_1C;

// 0x4 bytes, as far as is known
struct S_00166A5C_1C
{
    PunpunMovePoint* unk0; // 0
};

// A place that Punpun can jump to.
// 0x20 bytes, as far as is known
class PunpunMovePoint
{
public:
    sead::Vector3f mTrans; // 0
    sead::Quatf mQuat; // C
    bool mIsEnable; // 1C
    bool mIsExcluded; // 1D
    u8 unk1E[0x2];
};

extern PunpunStateMoveNrvJumpStart sPunpunStateMoveNrvJumpStart;
