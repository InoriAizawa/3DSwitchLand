#pragma once

#include "Enemy/WooGanSandShadowState.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace NrvAppearStep { class AppearStepNrvAppear; }
namespace NrvAppearStep { class AppearStepNrvDisappear; }
struct S_00272D48;
class WooGanSand;
class WooGanSandNrvAttack;
class WooGanSandNrvAttackStart;
class WooGanSandNrvAttackWait;
class WooGanSandNrvBlowDown;
class WooGanSandNrvDeath;
class WooGanSandNrvHide;
class WooGanSandNrvMove;
class WooGanSandNrvMoveRestart;
class WooGanSandNrvMoveStart;
class WooGanSandNrvPressDown;
class WooGanSandNrvSink;
class WooGanSandNrvWait;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// 0xc bytes, as far as is known
struct S_00272D48
{
    u8 unk0[0x8];
    f32 unk8; // 8
};

// A Goomba-like enemy that swims under the sand as a shadow and comes up to attack.
// 0x98 bytes
class WooGanSand : public al::MapObjActor
{
public:
    WooGanSand(const sead::SafeString& a1); // 00128D80
    virtual void init(const al::ActorInitInfo& info); // 0012890C v04
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 001284EC v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00127FDC v34
    virtual void control(); // 001289E0 v4C
    void setShadowState(WooGanSandShadowState state); // 00272B58
    void setVelocityZ(f32 z); // 00272D48
    void setVelocityX(f32 x); // 00272D70
    void walkToTarget(s32 speedType); // 00272934
    void exeMove(); // 00128A64
    void exeAttackStart(); // 00128764
    void onSwitchOn(); // 00128CDC
    void onSwitchOff(); // 00128D74

    s32 mTimer; // 60
    f32 unk64; // 64
    f32 unk68; // 68
    f32 mTargetDistance; // 6C
    sead::Vector3f mTargetPos; // 70
    u8 unk7C[0xc];
    u8 unk88; // 88
    u8 unk89; // 89
    bool mIsSwitchOff; // 8A
    bool mIsPlayerLost; // 8B
    s32 mPlayerLostTime; // 8C
    WooGanSandShadowState mShadowState; // 90
    u32 mAttackMsg; // 94
};

namespace al { bool sendMsg51(al::HitSensor* receiver, al::HitSensor* sender); } // 001E34F8
namespace al { bool isMsgGororiBigAttack(u32 msg); } // 00272D98
namespace al { bool isMsgGororiAttack(u32 msg); } // 00272DA8
namespace rp { bool isSensorWooGanSandBody(al::HitSensor* sensor); } // 00272DE0

extern WooGanSandNrvHide sWooGanSandNrvHide;
extern WooGanSandNrvWait sWooGanSandNrvWait;
extern WooGanSandNrvMoveStart sWooGanSandNrvMoveStart;
extern WooGanSandNrvMoveRestart sWooGanSandNrvMoveRestart;
extern WooGanSandNrvMove sWooGanSandNrvMove;
extern WooGanSandNrvAttackStart sWooGanSandNrvAttackStart;
extern WooGanSandNrvAttackWait sWooGanSandNrvAttackWait;
extern WooGanSandNrvAttack sWooGanSandNrvAttack;
extern WooGanSandNrvSink sWooGanSandNrvSink;
extern WooGanSandNrvPressDown sWooGanSandNrvPressDown;
extern WooGanSandNrvBlowDown sWooGanSandNrvBlowDown;
extern WooGanSandNrvDeath sWooGanSandNrvDeath;
extern NrvAppearStep::AppearStepNrvAppear sAppearStepNrvAppear;
extern NrvAppearStep::AppearStepNrvDisappear sAppearStepNrvDisappear;
