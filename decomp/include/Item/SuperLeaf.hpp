#pragma once

#include "Item/IAppearItem.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ItemMoveParam;
class PlayerFigureStatus;
struct S_002CF858;
struct S_002CF858_28;
struct S_002CF858_28_74;
class SuperLeaf;
class SuperLeafNrvPopUpFront;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class NerveStateBase; }

// 0x78 bytes, as far as is known
struct S_002CF858_28
{
    u8 unk0[0x74];
    S_002CF858_28_74* unk74; // 74
};

// 0x44 bytes, as far as is known
struct S_002CF858_28_74
{
    u8 unk0[0x40];
    PlayerFigureStatus* unk40; // 40
};

// 0x2c bytes, as far as is known
struct S_002CF858
{
    u8 unk0[0x28];
    S_002CF858_28* unk28; // 28
};

// 0x6c bytes
class SuperLeaf : public al::MapObjActor, public IAppearItem
{
public:
    SuperLeaf(const sead::SafeString& name); // 0027A944
    virtual void init(const al::ActorInitInfo& info); // 00323544 v04
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 003234A0 v34
    virtual void control(); // 00323798 v4C
    virtual void appearOnSpot(const sead::Vector3f& trans, const sead::Quatf& quat); // v60
    virtual void appearPopUpForward(const sead::Vector3f& trans, const sead::Quatf& quat); // 00323538 v64
    virtual void appearTakeOut(const sead::Vector3f& trans, const sead::Quatf& quat); // v68
    virtual void appearPopUpAbove(const sead::Vector3f& trans, const sead::Quatf& quat); // v6C
    virtual void appearPopUpStop(const sead::Vector3f& trans, const sead::Quatf& quat); // v70

    ItemMoveParam* mMoveParam; // 64
    al::NerveStateBase* mScaleState; // 68
};

namespace rp { void changePlayerFigureBySuperLeaf(al::HitSensor* playerSensor); } // 002CF858
namespace rp { bool addItemStockSuperLeaf(const sead::Vector3f& position); } // 002CFA40

extern SuperLeafNrvPopUpFront sSuperLeafNrvPopUpFront;
