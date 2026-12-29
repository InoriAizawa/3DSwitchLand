#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "MapObj/GeneratorEnemy.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class BrosWeaponHolder;
class HammerBros;
class HammerBrosHammerParam;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// 0x90 bytes, as far as is known
class HammerBrosHammer : public al::MapObjActor, public IThrowObj
{
public:
    HammerBrosHammer();
    virtual void init(const al::ActorInitInfo& info); // 0016C930 v04
    virtual void appear(); // 0016CB84 v0C
    virtual void kill(); // 0016CB4C v14
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 0016C84C v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0016C4C8 v34
    virtual s32 vf60() { return 0; } // never called: not in the game, v60
    virtual void startThrow(const sead::Vector3f& trans, const sead::Quatf& quat, const sead::Vector3f& velocity); // 0016C6DC v64
    virtual bool isThrown(); // 003298F8 v68
    virtual bool isEnableThrow() { return true; } // 00327AB8, v6C
    virtual void vf70(); // 00148A54 v70
    virtual void vf74() {} // 00148A58, v74
    virtual void attachToHand(); // 0016C838 v78
    void startParabola(f32 maxHeight, f32 gravity, f32 shortDistance); // 0025ACC8

    HammerBros* mHost; // 64
    HammerBrosHammerParam* mParam; // 68
    BrosWeaponHolder* mHolder; // 6C
    HammerBros* mCoinHost; // 70
    f32 mReach; // 74
    sead::Vector3f mLandTrans; // 78
    sead::Vector3f mTargetTrans; // 84
};
