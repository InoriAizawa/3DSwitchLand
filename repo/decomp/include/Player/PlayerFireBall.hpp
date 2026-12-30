#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerFireBall_60.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class PlayerFireBall;
class PlayerFireBallNrvMove;
class PlayerProperty;
struct S_C_003C92B4_6C;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class LiveActor; }
namespace alNerveFunction { class NerveActionCollector; }

// 0x4 bytes, as far as is known
struct S_C_003C92B4_6C
{
    u8 unk0[0x4];
};

// Bounces along the ground and off walls for 45 frames, or for 60 in water.
// 0x80 bytes
class PlayerFireBall : public al::MapObjActor, public PlayerFireBall_60
{
public:
    PlayerFireBall(const sead::SafeString& name, PlayerProperty* property, al::LiveActor* playerModel, const al::ActorInitInfo& info); // 001526D8
    virtual void init(const al::ActorInitInfo& info); // 00151EA0 v04
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 00151E30 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00151DFC v34
    virtual void shoot(); // 00151F24 v60
    virtual bool isDead(); // v64
    void exeMove(); // 00152284

    PlayerProperty* mProperty; // 64
    al::LiveActor* mPlayerModel; // 68
    u32 mMoveStep; // 6C
    bool mIsApplyGravity; // 70
    bool mIsInWater; // 71
    u8 unk72[0x2];
    sead::Vector3f mWaterSurfacePos; // 74
};

namespace al { bool isMsg44(u32 msg); } // 001BF6D8
namespace al { void initCreateActorNoPlacementInfo(al::LiveActor* a1, const al::ActorInitInfo& a2); } // 0027EE5C

extern PlayerFireBallNrvMove sPlayerFireBallNrvMove;
extern alNerveFunction::NerveActionCollector sPlayerFireBallNerveActionCollector;
