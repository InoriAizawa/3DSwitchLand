#pragma once

#include "Types.hpp"

class PunpunStateBattleParam;
struct S_C_003CCA30_1C;

// 0x4 bytes, as far as is known
struct S_C_003CCA30_1C
{
    u8 unk0[0x4];
};

// 0x14 bytes, as far as is known
class PunpunStateBattleParam
{
public:
    f32* mHeadDegreeMax; // 0
    f32* mHeadDampRate; // 4
    f32* mEyeMoveMax; // 8
    f32* mEyeDampRate; // C
    f32* mEyePopOutRate; // 10
};
