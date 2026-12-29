#pragma once

#include "Enemy/IThrowable.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class Barrel;
struct S_C_003C62D8_68;
struct S_C_003C62D8_74;
struct S_C_003C62D8_74_0;
namespace al { class ActorInitInfo; }
namespace al { class BreakModel; }
namespace al { class HitSensor; }

// 0x4 bytes, as far as is known
struct S_C_003C62D8_74
{
    S_C_003C62D8_74_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_C_003C62D8_74_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_C_003C62D8_68
{
    u8 unk0[0x4];
};

// Bowser holds it in his hand and throws it in the last battle.
// 0x78 bytes
class Barrel : public al::MapObjActor, public IThrowable
{
public:
    Barrel(const sead::SafeString& name); // 0025A2C8
    virtual void init(const al::ActorInitInfo& info); // 0012DB8C v04
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 0012DB50 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0012DA1C v34
    virtual void control(); // 0012DC9C v4C
    virtual bool isEnableThrow(); // v60
    virtual void startThrow(const sead::Vector3f& trans, const sead::Quatf& quat, const sead::Vector3f& velocity) {} // 00376C44 for its second parent, v64
    virtual void hold(sead::Matrix34f* holdMtx, sead::Vector3f* holdOffset); // v68
    virtual void startThrow(const sead::Vector3f& velocity); // v6C
    void rotateByRolling(bool isOnGround); // 00213B6C
    void controlRolling(bool isOnGround); // 00213C5C

    f32 mSpeed; // 64
    s32 mThrownStep; // 68
    sead::Matrix34f* mHoldMtx; // 6C
    sead::Vector3f* mHoldOffset; // 70
    al::BreakModel* mBreakModel; // 74
};
