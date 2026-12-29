#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class EnemyStateBlowDown;
struct S_C_003D3AC8_B0;
struct S_C_003D3AC8_B4;
class Sokuten;
class SokutenGridPos;
class SokutenNrvBlowDown;
class SokutenNrvFlip;
class SokutenNrvPressDown;
class SokutenNrvWait;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class LiveActor; }
namespace al { class MtxConnector; }

// 0x8 bytes, as far as is known
class SokutenGridPos
{
public:
    s32 mX; // 0
    s32 mZ; // 4
};

// 0x4 bytes, as far as is known
struct S_C_003D3AC8_B0
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_003D3AC8_B4
{
    u8 unk0[0x4];
};

// An enemy that flips over its edge from cell to cell of a grid, 200 units apart, along its rail or to and fro; Arg0 is the side that is up at first.
// 0xd0 bytes
class Sokuten : public al::MapObjActor
{
public:
    Sokuten(const sead::SafeString& name); // 003140E8
    virtual void init(const al::ActorInitInfo& info); // 00313AF0 v04
    virtual void initAfterPlacement(); // 00313858 v08
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 003137D8 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 003135D8 v34
    virtual void control(); // 00313D10 v4C
    void calcTransFromGridPos(sead::Vector3f* trans, const SokutenGridPos& gridPos); // 002179E4
    void calcGridPosFromTrans(SokutenGridPos* gridPos, const sead::Vector3f& trans); // 0037563C
    bool findNextGridPosOnRail(); // 00313910
    void exeWait(); // 00313EEC

    al::MtxConnector* mMtxConnector; // 60
    EnemyStateBlowDown* mStateBlowDown; // 64
    sead::Quatf mJumpStartQuat; // 68
    sead::Quatf mInitQuat; // 78
    sead::Vector3f mInitTrans; // 88
    sead::Quatf mQuat; // 94
    sead::Vector3f mTrans; // A4
    SokutenGridPos mGridPos; // B0
    SokutenGridPos mNextGridPos; // B8
    s32 mDir; // C0
    s32 mMinGridX; // C4
    s32 mMaxGridX; // C8
    bool mIsTop; // CC
    bool mIsNextTop; // CD
    u8 unkCE[0x2];
};

namespace rp { bool trySetShadowLengthAllByArg(al::LiveActor* actor, const al::ActorInitInfo& info, s32 argIndex, bool isKeepShown); } // 001E16E8

extern SokutenNrvWait sSokutenNrvWait;
extern SokutenNrvFlip sSokutenNrvFlip;
extern SokutenNrvPressDown sSokutenNrvPressDown;
extern SokutenNrvBlowDown sSokutenNrvBlowDown;
