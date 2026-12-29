#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class PunpunStageDamageFire;
class PunpunStageDamageFireNrvWait;
class PunpunStageDamageLine;
struct S_001BA860_0;
struct S_C_003CFDB4_60;
struct S_C_003CFDB4_68;
namespace al { class ActorInitInfo; }

// 0x8 bytes, as far as is known
struct S_001BA860_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_C_003CFDB4_68
{
    PunpunStageDamageLine* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003CFDB4_60
{
    u8 unk0[0x4];
};

// The fire around the arena of Pom Pom's stage: one effect and four lines that hurt the player.
// 0xac bytes
class PunpunStageDamageFire : public al::MapObjActor
{
public:
    PunpunStageDamageFire(const sead::SafeString& name); // 001A01D4
    virtual void init(const al::ActorInitInfo& info); // 0019FFB8 v04
    virtual void kill(); // 001A0158 v14

    sead::PtrArray<PunpunStageDamageLine> mDamageLines; // 60
    u8 unk6C[0x10];
    sead::Matrix34f mSeMtx; // 7C
};

extern PunpunStageDamageFireNrvWait sPunpunStageDamageFireNrvWait;
