#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class BlockRail;
class BlockRailRider;
struct S_0014788C_;
struct S_0014788C_0;
struct S_0014788C_0_0;
struct S_0014788C__0;

// 0x68 bytes, as far as is known
struct S_0014788C_0
{
    S_0014788C_0_0* unk0; // 0
    u8 unk4[0x5c];
    S_0014788C_0* unk60; // 60
    S_0014788C_0* unk64; // 64
};

// 0x74 bytes, as far as is known
struct S_0014788C_0_0
{
    u8 unk0[0x64];
    s32 unk64; // 64
    u8 unk68[0x8];
    s32 unk70; // 70
};

// 0x64 bytes, as far as is known
struct S_0014788C__0
{
    u8 unk0[0x60];
    s32 unk60; // 60
};

// Moves along connected block rails, from one onto the next.
// 0xc bytes, as far as is known
class BlockRailRider
{
public:
    BlockRailRider(); // 00147AD4
    void setRail(BlockRail* rail, f32 coord); // 0014788C
    void move(sead::Vector3f* pos, sead::Vector3f* dir, f32 speed); // 001478A0
    void reverse(); // 00147ABC
    bool isOnRail(); // 00327AA8
    bool trySetRailOnArrow(const sead::Vector3f& start, const sead::Vector3f& end); // 002CCCEC
    bool calcPosAndDir(sead::Vector3f* pos, sead::Vector3f* dir); // 0026D19C

    BlockRail* mRail; // 0
    f32 mCoord; // 4
    bool mIsForward; // 8
    bool mIsReachedTerminater; // 9
    u8 unkA[0x2];
};

// 0x4 bytes, as far as is known
struct S_0014788C_
{
    S_0014788C__0* unk0; // 0
};
