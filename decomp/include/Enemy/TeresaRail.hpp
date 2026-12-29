#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_C_003C53C8_64;
class TeresaRail;
class TeresaRailNrvDie;
class TeresaRailNrvMove;
class TeresaRailNrvReaction;
class TeresaRailNrvReactionAppear;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// 0x4 bytes, as far as is known
struct S_C_003C53C8_64
{
    u8 unk0[0x4];
};

// A Boo that floats along a rail and never hides from the player's eyes.
// 0x74 bytes
class TeresaRail : public al::MapObjActor
{
public:
    TeresaRail(const sead::SafeString& a1); // 001251E8
    virtual void init(const al::ActorInitInfo& info); // 00124F90 v04
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 00124F24 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00124DF8 v34
    virtual void control(); // 0012503C v4C
    void exeMove(); // 001250BC

    f32 mMoveSpeed; // 60
    s32 mWaveFrame; // 64
    sead::Vector3f mEyeOffset; // 68
};

extern TeresaRailNrvMove sTeresaRailNrvMove;
extern TeresaRailNrvReaction sTeresaRailNrvReaction;
extern TeresaRailNrvReactionAppear sTeresaRailNrvReactionAppear;
extern TeresaRailNrvDie sTeresaRailNrvDie;
extern sead::Vector3f sTeresaRailCoinOffset;
