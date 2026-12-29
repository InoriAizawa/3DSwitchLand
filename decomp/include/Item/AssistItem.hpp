#pragma once

#include "Item/IAppearItem.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class AssistItem;
class AssistItemNrvPopUpFront;
class AssistItemNrvWait;
class ItemMoveParam;
class PlayerFigureStatus;
struct S_0011773C_28;
struct S_0011773C_28_74;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class NerveExecutor; }

// 0x78 bytes, as far as is known
struct S_0011773C_28
{
    u8 unk0[0x74];
    S_0011773C_28_74* unk74; // 74
};

// 0x44 bytes, as far as is known
struct S_0011773C_28_74
{
    u8 unk0[0x40];
    PlayerFigureStatus* unk40; // 40
};

// The leaf of the assist block that makes the player invincible; the power-up worn until then goes to the stock.
// 0x6c bytes
class AssistItem : public al::MapObjActor, public IAppearItem
{
public:
    AssistItem(const sead::SafeString& a1); // 001179F0
    virtual void init(const al::ActorInitInfo& info); // 001177E0 v04
    virtual void appear(); // 001179D0 v0C
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0011773C v34
    virtual void control(); // 0027FF30 v4C
    virtual void appearOnSpot(const sead::Vector3f& trans, const sead::Quatf& quat); // v60
    virtual void appearTakeOut(const sead::Vector3f& trans, const sead::Quatf& quat) {} // 00376ACC for its second parent, v64
    virtual void appearPopUpForward(const sead::Vector3f& trans, const sead::Quatf& quat); // 001177D4 v68
    virtual void appearPopUpAbove(const sead::Vector3f& trans, const sead::Quatf& quat); // v6C
    virtual void appearPopUpStop(const sead::Vector3f& trans, const sead::Quatf& quat); // v70

    ItemMoveParam* mMoveParam; // 64
    al::NerveExecutor* mScaleState; // 68
};

namespace rp { void changePlayerInvincible(al::HitSensor* player); } // 002CE818
namespace rp { bool tryStockPlayerItem(const sead::Vector3f& trans); } // 002D1034

extern AssistItemNrvPopUpFront sAssistItemNrvPopUpFront;
extern AssistItemNrvWait sAssistItemNrvWait;
