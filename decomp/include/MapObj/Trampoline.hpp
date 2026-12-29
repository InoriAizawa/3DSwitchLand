#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class PlayerBindPuppet;
class Trampoline;
class TrampolineNrvReaction;
class TrampolineNrvWait;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class LiveActor; }
namespace al { namespace NrvRailMoveMovement { class RailMoveMovementNrvMove; } }
namespace al { class RailMoveMovement; }

// 0x88 bytes
class Trampoline : public al::MapObjActor
{
public:
    Trampoline(const sead::SafeString& a1); // 00127734
    virtual void init(const al::ActorInitInfo& info); // 00127398 v04
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00127254 v34
    virtual void control(); // 001274D0 v4C
    void exeReaction(); // 0012757C

    al::RailMoveMovement* mRailMoveMovement; // 60
    PlayerBindPuppet* mPlayerPuppet; // 64
    s32 mFloorTouchTimer; // 68
    s32 mJumpPower; // 6C
    sead::Vector3f mClippingCenter; // 70
    s32 mJumpInputTimer; // 7C
    s32 mRailWaitTimer; // 80
    bool mIsBounced; // 84
    bool mIsKeepHorizontalSpeed; // 85
    u8 unk86[0x2];
};

namespace al { al::RailMoveMovement* tryCreateRailMoveMovement(al::LiveActor* actor, const al::ActorInitInfo& info, const char* speedKey, const char* moveTypeKey); } // 001E4A68

extern TrampolineNrvWait sTrampolineNrvWait;
extern TrampolineNrvReaction sTrampolineNrvReaction;
extern al::NrvRailMoveMovement::RailMoveMovementNrvMove sRailMoveMovementNrvMove;
