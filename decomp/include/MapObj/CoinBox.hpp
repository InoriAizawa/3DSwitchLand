#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class CoinBox;
class CoinBoxNrvAttach;
class CoinBoxNrvBlow;
class CoinBoxNrvReaction;
class CoinBoxNrvWait;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class LiveActor; }

// A coin block that the player wears on the head: it gives a coin for every 5 meters walked.
// 0x80 bytes
class CoinBox : public al::MapObjActor
{
public:
    CoinBox(const sead::SafeString& name); // 0030FFB8
    virtual void init(const al::ActorInitInfo& info); // 0030F758 v04
    virtual void appear(); // 0030F894 v0C
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0030F52C v34
    void blow(bool isAtGoal, bool isBlowLow); // 0030FEB4
    void exeAttach(); // 0030FAB4
    void exeBlow(); // 0030F8F4

    al::HitSensor* mPlayerSensor; // 60
    bool mIsMiniAction; // 64
    u8 unk65[0x3];
    f32 mMoveDistance; // 68
    sead::Vector3f mLastTrans; // 6C
    s32 mCoinNum; // 78
    bool mIsRemovedAtGoal; // 7C
    u8 unk7D[0x3];
};

namespace rp { bool tryWearCoinBox(al::HitSensor* playerSensor, al::HitSensor* boxSensor); } // 00217EBC
namespace al { void setShadowSizeRate(al::LiveActor* actor, const char* shadowName, const sead::Vector3f& rate); } // 00262A18

extern CoinBoxNrvWait sCoinBoxNrvWait;
extern CoinBoxNrvReaction sCoinBoxNrvReaction;
extern CoinBoxNrvAttach sCoinBoxNrvAttach;
extern CoinBoxNrvBlow sCoinBoxNrvBlow;
