#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class PlayerBindEndParam;
class PlayerBindPuppet;
class Rope;
class RopeNrvFall;
class RopeNrvStandBy;
class RopeNrvStart;
class RopeNrvWait;
struct S_002CF3CC;
struct S_002CF3CC_0;
struct S_C_003D21D4_EC;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class LiveActor; }

// 0x4 bytes, as far as is known
struct S_C_003D21D4_EC
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_002CF3CC
{
    S_002CF3CC_0* unk0; // 0
};

// 0x38 bytes, as far as is known
struct S_002CF3CC_0
{
    u8 unk0[0x34];
    s32 unk34; // 34
};

// A rope between two points that the player walks along or slides down.
// 0x13c bytes
class Rope : public al::MapObjActor
{
public:
    Rope(const sead::SafeString& a1); // 002D94F8
    virtual void init(const al::ActorInitInfo& info); // 002D8F34 v04
    virtual void movement(); // 0026DF00 v1C
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 002D8570 v34
    bool movePuppet(); // 00224210
    void endBind(const sead::Vector3f& moveDir, const sead::Vector3f& jumpDir, bool isAtEdge); // 002244F8
    void initRopeBase(const al::ActorInitInfo& info); // 002D8978
    void updateSway(); // 002D8B68
    void updatePuppetQuat(f32 input); // 002D8DFC
    void startBind(al::HitSensor* playerSensor, al::HitSensor* self); // 002D9244
    f32 calcFrontRate(); // 0036D99C
    void exeWait(); // 002D86DC
    bool tryJump(); // 00223F2C

    sead::Vector3f mRopeDir; // 60
    sead::Vector3f mEndPos; // 6C
    sead::Vector3f mEndJointTrans; // 78
    sead::Vector3f mCenterJointTrans; // 84
    sead::Vector3f mSensorPos; // 90
    sead::Vector3f mCenterPos; // 9C
    f32 mStartMargin; // A8
    f32 mEndMargin; // AC
    sead::Matrix34f mShadowMtx; // B0
    sead::Vector3f mBindOffset; // E0
    s32 mSwayFrame; // EC
    sead::Vector3f mSwayVelocity; // F0
    sead::Vector3f mSwayOffset; // FC
    f32 mSwayRate; // 108
    f32 mSwayVelocityMax; // 10C
    al::HitSensor* mPlayerSensor; // 110
    PlayerBindPuppet* mPuppet; // 114
    sead::Quatf mPuppetQuat; // 118
    sead::Vector3f mPuppetTrans; // 128
    f32 mSlideSpeed; // 134
    bool mIsFaceEnd; // 138
    bool mIsStop; // 139
    u8 unk13A; // 13A
    bool mCanJumpOffAtEnd; // 13B
};

namespace al { void setShadowBaseMtxPtr(al::LiveActor* actor, sead::Matrix34f* mtx, s32 index); } // 001CD874
namespace al { bool moveRail(al::LiveActor* actor, f32 speed); } // 00260E60
namespace al { void setSyncRailToEnd(al::LiveActor* actor); } // 0027F360
namespace rp { void validatePuppetAttack(PlayerBindPuppet* puppet); } // 002CF3CC

extern RopeNrvStandBy sRopeNrvStandBy;
extern RopeNrvStart sRopeNrvStart;
extern RopeNrvWait sRopeNrvWait;
extern RopeNrvFall sRopeNrvFall;
extern PlayerBindEndParam sRopeBindEndParams[8];
extern const char* data_0042FDF0;
extern const char* data_0042FE0C;
extern const char* data_0042FE28;
extern const char* data_0042FE44;
extern const char* data_0042FE60;
extern s32 data_0042FE7C;
extern s32 data_0042FE98;
