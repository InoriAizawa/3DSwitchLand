#pragma once

#include "Item/IAppearItem.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ItemMoveParam;
class PlayerSuperStar;
struct S_0019F844_10;
struct S_0019F844_4;
struct S_0019F844_4_0;
struct S_0019F844_8;
struct S_002CF81C;
struct S_002CF81C_28;
struct S_002CF81C_28_74;
struct S_002CF81C_28_74_40;
class SuperStar;
class SuperStarNrvAppearPopUpForward;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class NerveStateBase; }

// 0x44 bytes, as far as is known
struct S_0019F844_4_0
{
    u8 unk0[0x40];
    s32 unk40; // 40
};

// 0x78 bytes, as far as is known
struct S_002CF81C_28
{
    u8 unk0[0x74];
    S_002CF81C_28_74* unk74; // 74
};

// 0x58 bytes, as far as is known
struct S_002CF81C_28_74
{
    u8 unk0[0x40];
    S_002CF81C_28_74_40* unk40; // 40
    u8 unk44[0x10];
    PlayerSuperStar* unk54; // 54
};

// 0x4 bytes, as far as is known
struct S_002CF81C_28_74_40
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0019F844_4
{
    S_0019F844_4_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0019F844_8
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0019F844_10
{
    s32* unk0; // 0
};

// 0x2c bytes, as far as is known
struct S_002CF81C
{
    u8 unk0[0x28];
    S_002CF81C_28* unk28; // 28
};

// The star that makes the player invincible for a while.
// 0x6c bytes
class SuperStar : public al::MapObjActor, public IAppearItem
{
public:
    SuperStar(const sead::SafeString& name); // 00323BC8
    virtual void init(const al::ActorInitInfo& info); // 00323874 v04
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 003237A0 v34
    virtual void control(); // 00323A44 v4C
    virtual void appearOnSpot(const sead::Vector3f& trans, const sead::Quatf& quat); // v60
    virtual void appearTakeOut(const sead::Vector3f& trans, const sead::Quatf& quat) {} // 00377B28 for its second parent, v64
    virtual void appearPopUpForward(const sead::Vector3f& trans, const sead::Quatf& quat); // 00323868 v68
    virtual void appearPopUpAbove(const sead::Vector3f& trans, const sead::Quatf& quat); // v6C
    virtual void appearPopUpStop(const sead::Vector3f& trans, const sead::Quatf& quat); // v70
    void appearBySwitch(); // 0032380C
    void exeBound(); // 00323A54

    ItemMoveParam* mMoveParam; // 64
    al::NerveStateBase* mScaleState; // 68
};

namespace rp { void startLineStarBgm(const char* name); } // 0025FB74
namespace rp { void startPlayerSuperStar(al::HitSensor* playerSensor); } // 002CF81C

extern u8 data_003D5E6C[];
extern SuperStarNrvAppearPopUpForward sSuperStarNrvAppearPopUpForward;
