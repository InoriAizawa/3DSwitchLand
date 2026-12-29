#pragma once

#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_00211F40;
struct S_002120E0;
class WalkerStateChaseParam;
class WalkerStateWanderParam;
namespace nngx { class Lut; }

// 0x6c bytes, as far as is known
class WalkerStateWanderParam
{
public:
    WalkerStateWanderParam(s32 waitTime, s32 walkTime, const char* walkActionName, f32 walkAccel, f32 turnSpeedDegree, f32 nearTargetDistance, const char* waitActionName); // 001A633C
    WalkerStateWanderParam(); // 00211C44
    ~WalkerStateWanderParam(); // 001A6398

    s32 mWaitTime; // 0
    s32 mWalkTime; // 4
    f32 mWalkAccel; // 8
    f32 mTurnSpeedDegree; // C
    f32 mNearTargetDistance; // 10
    sead::FixedSafeString<32> mWalkActionName; // 14
    sead::FixedSafeString<32> mWaitActionName; // 40
};

// 0x4 bytes, as far as is known
struct S_002120E0
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00211F40
{
    s32 unk0; // 0
};

// 0x70 bytes, as far as is known
class WalkerStateChaseParam
{
public:
    WalkerStateChaseParam(bool isEndless, bool isEndByStatue, const char* chaseActionName, f32 chaseAccel, f32 chaseTimeOutOfSight, f32 chaseTimeMax, f32 turnSpeedDegree, f32 endTime, const char* endActionName); // 001A1578
    WalkerStateChaseParam(); // 00211CC4
    ~WalkerStateChaseParam(); // 001A15F0

    f32 mChaseAccel; // 0
    s32 mChaseTimeOutOfSight; // 4
    s32 mChaseTimeMax; // 8
    f32 mTurnSpeedDegree; // C
    s32 mEndTime; // 10
    bool mIsEndless; // 14
    bool mIsEndByStatue; // 15
    u8 unk16[0x2];
    sead::FixedSafeString<32> mChaseActionName; // 18
    sead::FixedSafeString<32> mEndActionName; // 44
};

void __aeabi_atexit(); // 00211C40
namespace nngx { nngx::Lut* getBoundLut(s32 index); } // 00211D9C
namespace nngx { void writeRegisters(s32 firstRegister, s32 count, void* values); } // 00211DD0
namespace nngx { void addDummyCommand(s32 firstRegister, s32 count); } // 00211ED8
f32 reduceAngleF(s32* outQuadrant, s32 bits, f32 angle); // 00211F40
f32 underflowF(); // 00212094
s32 classifyFloat(s32 bits); // 002120A4
s32 getErrno(); // 002120D0
void setErrno(s32 value); // 002120E0
