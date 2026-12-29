#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class PeraObj;
class PeraObjNrvBreak;
class PeraObjNrvBreakFire;
class PeraObjNrvWait;
struct S_C_003D3900_64;
struct S_C_003D3900_64_0;
namespace al { class ActorInitInfo; }
namespace al { class BreakModel; }
namespace al { class HitSensor; }
namespace al { class MtxConnector; }

// 0x4 bytes, as far as is known
struct S_C_003D3900_64
{
    S_C_003D3900_64_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_C_003D3900_64_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// A flat picture of an enemy that breaks when it is hit and may hold a coin or a 1-Up.
// 0x88 bytes
class PeraObj : public al::MapObjActor
{
public:
    PeraObj(const sead::SafeString& name); // 003133E8
    virtual void init(const al::ActorInitInfo& info); // 0031320C v04
    virtual void initAfterPlacement(); // 00313118 v08
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 003130A4 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00312ED8 v34

    al::MtxConnector* mMtxConnector; // 60
    al::BreakModel* mBreakModel; // 64
    sead::Vector3f mInitTrans; // 68
    sead::Quatf mInitQuat; // 74
    bool mIsCoin; // 84
    bool mIsOneUp; // 85
    u8 unk86[0x2];
};

extern PeraObjNrvWait sPeraObjNrvWait;
extern PeraObjNrvBreak sPeraObjNrvBreak;
extern PeraObjNrvBreakFire sPeraObjNrvBreakFire;
