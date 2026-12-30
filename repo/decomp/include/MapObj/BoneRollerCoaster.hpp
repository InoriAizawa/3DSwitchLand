#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class BlockRailRider;
class BoneRollerCoasterNrvFall;
class BoneRollerCoasterNrvStop;
class BoneRollerCoasterNrvWait;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class SwitchKeepOnAreaGroup; }
namespace al { class SwitchOnAreaGroup; }

// The skeleton coaster: starts when the player steps on it, rolls along block rails and falls where they end.
// 0xb0 bytes
class BoneRollerCoaster : public al::MapObjActor
{
public:
    BoneRollerCoaster(const sead::SafeString& name); // 00179A3C
    virtual void init(const al::ActorInitInfo& info); // 001794B8 v04
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00178ED8 v34
    virtual void control(); // 001795AC v4C
    void exeFall(); // 00179744

    BlockRailRider* mBlockRailRider; // 60
    al::SwitchKeepOnAreaGroup* mSwitchKeepOnAreaGroup; // 64
    al::SwitchOnAreaGroup* mSwitchOnAreaGroup; // 68
    sead::Quatf mStartQuat; // 6C
    sead::Vector3f mFallVelocity; // 7C
    f32 mAccel; // 88
    s32 unk8C; // 8C
    s32 unk90; // 90
    u8 unk94[0x4];
    f32 mSpeed; // 98
    f32 mWheelAngleL; // 9C
    f32 mWheelAngleR; // A0
    f32 mWheelRotateSpeedL; // A4
    f32 mWheelRotateSpeedR; // A8
    bool mIsFirstFall; // AC
    u8 unkAD[0x3];
};

extern BoneRollerCoasterNrvWait sBoneRollerCoasterNrvWait;
extern BoneRollerCoasterNrvFall sBoneRollerCoasterNrvFall;
extern BoneRollerCoasterNrvStop sBoneRollerCoasterNrvStop;
