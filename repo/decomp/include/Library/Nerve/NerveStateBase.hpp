#pragma once

#include "Types.hpp"

class EnemyStateAirDamageNrvFall;
class EnemyStateAirDamageNrvFallOnActor;
struct S_00198BD8_0;
struct S_00198BD8_10;
struct S_001E34DC;
struct S_001E34DC_28;
struct S_001E34DC_28_0;
namespace al { class HitSensor; }

// 0x38 bytes, as far as is known
struct S_00198BD8_0
{
    u8 unk0[0x2c];
    s32 unk2C; // 2C
    u8 unk30[0x4];
    s32 unk34; // 34
};

// 0x2c bytes, as far as is known
struct S_001E34DC
{
    u8 unk0[0x28];
    S_001E34DC_28* unk28; // 28
};

// 0x38 bytes, as far as is known
struct S_001E34DC_28_0
{
    u8 unk0[0x34];
    s32 unk34; // 34
};

// 0x20 bytes, as far as is known
struct S_00198BD8_10
{
    u8 unk0[0x14];
    f32* unk14; // 14
    f32* unk18; // 18
    f32* unk1C; // 1C
};

// 0x4 bytes, as far as is known
struct S_001E34DC_28
{
    S_001E34DC_28_0* unk0; // 0
};

namespace al { bool sendMsg52(al::HitSensor* receiver, al::HitSensor* sender); } // 001E34DC

extern EnemyStateAirDamageNrvFall sEnemyStateAirDamageNrvFall;
extern EnemyStateAirDamageNrvFallOnActor sEnemyStateAirDamageNrvFallOnActor;
