#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class CourseMiniature;
class PlayerBindPuppet;
struct S_001E49BC;
struct S_00430504;
struct S_C_003D4508_6C;
struct S_C_003D4508_70;
class WarpLift;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// 0xc bytes, as far as is known
struct S_C_003D4508_6C
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x10 bytes, as far as is known
struct S_C_003D4508_70
{
    S_001E49BC* unk0; // 0
    S_00430504* unk4; // 4
    s32 unk8; // 8
    CourseMiniature* unkC; // C
};

// A lift that holds the player and takes them from point to point.
// 0x84 bytes
class WarpLift : public al::MapObjActor
{
public:
    WarpLift(const sead::SafeString& name); // 00319D70
    virtual void init(const al::ActorInitInfo& info); // 00319BF0 v04
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00319B5C v34

    PlayerBindPuppet* mPuppet; // 60
    s32 mPointNum; // 64
    s32 mWaitFrame; // 68
    sead::Vector3f* mPointTranses; // 6C
    sead::Quatf* mPointQuats; // 70
    s32 unk74; // 74
    sead::Vector3f mPuppetOffset; // 78
};
