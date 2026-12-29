#pragma once

#include "Item/IAppearItem.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class DemoSceneObjHolder;
class ItemMoveParam;
class ItemStateScale;
class PlayerFigureStatus;
struct S_00176F74_28;
struct S_00176F74_28_74;
class SuperLeafSpecial;
class SuperLeafSpecialNrvPopUpFront;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// 0x78 bytes, as far as is known
struct S_00176F74_28
{
    u8 unk0[0x74];
    S_00176F74_28_74* unk74; // 74
};

// 0x44 bytes, as far as is known
struct S_00176F74_28_74
{
    u8 unk0[0x40];
    PlayerFigureStatus* unk40; // 40
};

// The leaf that makes the player an invincible white raccoon after many misses.
// 0x6c bytes
class SuperLeafSpecial : public al::MapObjActor, public IAppearItem
{
public:
    SuperLeafSpecial(const sead::SafeString& name); // 0027A908
    virtual void init(const al::ActorInitInfo& info); // 00177018 v04
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00176F74 v34
    virtual void control(); // 00177230 v4C
    virtual void appearOnSpot(const sead::Vector3f& trans, const sead::Quatf& quat); // v60
    virtual void appearTakeOut(const sead::Vector3f& trans, const sead::Quatf& quat); // v64
    virtual void appearPopUpForward(const sead::Vector3f& trans, const sead::Quatf& quat); // 0017700C v68
    virtual void appearPopUpAbove(const sead::Vector3f& trans, const sead::Quatf& quat); // v6C
    virtual void appearPopUpStop(const sead::Vector3f& trans, const sead::Quatf& quat); // v70

    ItemMoveParam* mMoveParam; // 64
    ItemStateScale* mScaleState; // 68
};

namespace rp { void changePlayerFigureBySuperLeafSpecial(al::HitSensor* playerSensor); } // 002CFCA8
namespace rp { bool tryStartDemoWithPuppet(DemoSceneObjHolder* demoObjHolder); } // 002CFCD0
namespace rp { bool addItemStockSuperLeafSpecial(const sead::Vector3f& position); } // 002CFD2C

extern SuperLeafSpecialNrvPopUpFront sSuperLeafSpecialNrvPopUpFront;
