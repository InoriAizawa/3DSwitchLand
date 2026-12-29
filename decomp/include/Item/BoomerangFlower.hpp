#pragma once

#include "Item/IAppearItem.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class BoomerangFlower;
class BoomerangFlowerNrvAppearOnSpot;
class BoomerangFlowerNrvOnGround;
class BoomerangFlowerNrvPopUpAbove;
class BoomerangFlowerNrvPopUpFront;
class BoomerangFlowerNrvTakeOut;
class BoomerangFlowerNrvWait;
class ItemMoveParam;
class PlayerFigureStatus;
struct S_00157944;
struct S_00157944_28;
struct S_00157944_28_74;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class NerveStateBase; }

// 0x78 bytes, as far as is known
struct S_00157944_28
{
    u8 unk0[0x74];
    S_00157944_28_74* unk74; // 74
};

// 0x44 bytes, as far as is known
struct S_00157944_28_74
{
    u8 unk0[0x40];
    PlayerFigureStatus* unk40; // 40
};

// 0x2c bytes, as far as is known
struct S_00157944
{
    u8 unk0[0x28];
    S_00157944_28* unk28; // 28
};

// 0x6c bytes
class BoomerangFlower : public al::MapObjActor, public IAppearItem
{
public:
    BoomerangFlower(const sead::SafeString& a1); // 00157C04
    virtual void init(const al::ActorInitInfo& info); // 001579E8 v04
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 0027D538 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00157944 v34
    virtual void control(); // 00157BFC v4C
    virtual void appearOnSpot(const sead::Vector3f& trans, const sead::Quatf& quat); // v60
    virtual void appearPopUpForward(const sead::Vector3f& trans, const sead::Quatf& quat); // 001579DC v64
    virtual void appearTakeOut(const sead::Vector3f& trans, const sead::Quatf& quat); // v68
    virtual void appearPopUpAbove(const sead::Vector3f& trans, const sead::Quatf& quat); // v6C
    virtual void appearPopUpStop(const sead::Vector3f& trans, const sead::Quatf& quat); // v70

    ItemMoveParam* mMoveParam; // 64
    al::NerveStateBase* mScaleState; // 68
};

namespace rp { void changePlayerFigureByBoomerangFlower(al::HitSensor* playerSensor); } // 002CF72C
namespace rp { bool addItemStockBoomerangFlower(const sead::Vector3f& position); } // 002CFA0C

extern BoomerangFlowerNrvWait sBoomerangFlowerNrvWait;
extern BoomerangFlowerNrvAppearOnSpot sBoomerangFlowerNrvAppearOnSpot;
extern BoomerangFlowerNrvPopUpAbove sBoomerangFlowerNrvPopUpAbove;
extern BoomerangFlowerNrvPopUpFront sBoomerangFlowerNrvPopUpFront;
extern BoomerangFlowerNrvTakeOut sBoomerangFlowerNrvTakeOut;
extern BoomerangFlowerNrvOnGround sBoomerangFlowerNrvOnGround;
