#pragma once

#include "Item/IAppearItem.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class FireFlower;
class FireFlowerNrvPopUpFront;
class ItemMoveParam;
class PlayerFigureStatus;
struct S_0011A0D0_28;
struct S_0011A0D0_28_74;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class NerveStateBase; }

// 0x78 bytes, as far as is known
struct S_0011A0D0_28
{
    u8 unk0[0x74];
    S_0011A0D0_28_74* unk74; // 74
};

// 0x44 bytes, as far as is known
struct S_0011A0D0_28_74
{
    u8 unk0[0x40];
    PlayerFigureStatus* unk40; // 40
};

// 0x6c bytes
class FireFlower : public al::MapObjActor, public IAppearItem
{
public:
    FireFlower(const sead::SafeString& name); // 0027ABA8
    virtual void init(const al::ActorInitInfo& info); // 0011A174 v04
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0011A0D0 v34
    virtual void control(); // 0011A384 v4C
    virtual void appearOnSpot(const sead::Vector3f& trans, const sead::Quatf& quat); // v60
    virtual void appearPopUpForward(const sead::Vector3f& trans, const sead::Quatf& quat); // 0011A168 v64
    virtual void appearTakeOut(const sead::Vector3f& trans, const sead::Quatf& quat); // v68
    virtual void appearPopUpAbove(const sead::Vector3f& trans, const sead::Quatf& quat); // v6C
    virtual void appearPopUpStop(const sead::Vector3f& trans, const sead::Quatf& quat); // v70

    ItemMoveParam* mMoveParam; // 64
    al::NerveStateBase* mScaleState; // 68
};

namespace rp { void changePlayerFigureByFireFlower(al::HitSensor* playerSensor); } // 002CE7F0
namespace rp { bool addItemStockFireFlower(const sead::Vector3f& position); } // 002CEFA4

extern FireFlowerNrvPopUpFront sFireFlowerNrvPopUpFront;
