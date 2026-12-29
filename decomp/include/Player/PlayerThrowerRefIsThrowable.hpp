#pragma once

#include "Types.hpp"

class PlayerBoomerangThrower;
class PlayerBoomerangThrowerRef;
class PlayerFireBallThrowerRef;
class PlayerThrowObjPool;
struct S_00357398_4;
struct S_003573A8_4;

// 0x8 bytes, as far as is known
class PlayerFireBallThrowerRef
{
public:
    void throwObj(); // 002D4104
    bool isThrowable(); // 00357398

    u8 unk0[0x4];
    PlayerThrowObjPool* mThrower; // 4
};

// 0x8 bytes, as far as is known
class PlayerBoomerangThrowerRef
{
public:
    void startThrow(); // 002D4114
    bool isThrowable(); // 003573A8

    u8 unk0[0x4];
    PlayerBoomerangThrower* mThrower; // 4
};

// 0x4 bytes, as far as is known
struct S_00357398_4
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003573A8_4
{
    s32* unk0; // 0
};
