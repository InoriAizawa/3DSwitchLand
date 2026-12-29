#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class PropellerBlock;
class PropellerBlockNrvAppear;
class PropellerBlockNrvAttach;
class PropellerBlockNrvWait;
class PropellerBlockPropeller;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class LiveActor; }

// The box with a propeller that the player puts on by jumping against it from below.
// 0x7c bytes
class PropellerBlock : public al::MapObjActor
{
public:
    PropellerBlock(const sead::SafeString& name); // 001534E8
    virtual void init(const al::ActorInitInfo& info); // 001529A0 v04
    virtual void appear(); // 00152ACC v0C
    virtual void kill(); // 00152AAC v14
    virtual void startClipped(); // 00152980 v28
    virtual void endClipped(); // 00152804 v2C
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 0015297C v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00152824 v34
    virtual void control(); // 00152B48 v4C
    void blow(bool isAtGoal, bool isBlowLow); // 00153358
    void startActionWithPropeller(const char* actionName); // 00262B0C
    void exeBlow(); // 00152C74
    void exeAttach(); // 00152E3C

    al::HitSensor* mPlayerSensor; // 60
    f32 mRotateRate; // 64
    s32 unk68; // 68
    s32 unk6C; // 6C
    bool mIsMiniWait; // 70
    bool mIsPlayerOn; // 71
    bool mIsAppearHipDrop; // 72
    bool mIsExistPropellerAnim; // 73
    bool mIsRemovedAtGoal; // 74
    u8 unk75[0x3];
    PropellerBlockPropeller* mPropeller; // 78
};

namespace al { void setSklAnimFrameRate(al::LiveActor* actor, s32 index, f32 rate); } // 00243934
namespace rp { bool tryWearPropellerBlock(al::HitSensor* playerSensor, al::HitSensor* blockSensor); } // 00262D3C
namespace al { bool isMsg3(u32 msg); } // 00262D88
namespace al { bool isMsg31(u32 msg); } // 00262D98
namespace al { bool isSklAnimPlaying(al::LiveActor* actor, const char* name, s32 index); } // 0027DB64
namespace rp { bool isPlayerPropellerJump(al::HitSensor* playerSensor); } // 002CF444

extern PropellerBlockNrvAppear sPropellerBlockNrvAppear;
extern PropellerBlockNrvWait sPropellerBlockNrvWait;
extern PropellerBlockNrvAttach sPropellerBlockNrvAttach;
