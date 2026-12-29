#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class HammerBrosHammerNrvHold;
class HammerBrosHammerNrvMove;

// 0x4 bytes, as far as is known
struct S_0011AEB4_9C
{
    u8 unk0[0x4];
};

extern HammerBrosHammerNrvHold sHammerBrosHammerNrvHold;
extern HammerBrosHammerNrvMove sHammerBrosHammerNrvMove;
extern sead::Vector3f sHammerBrosHammerHandOffset;
