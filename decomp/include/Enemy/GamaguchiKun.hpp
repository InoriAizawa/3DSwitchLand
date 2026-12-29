#pragma once

#include "Enemy/GamaguchiKunItemType.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class CoinCharger;
class EnemyStateBlowDown;
class EnemyStateBlowDownParam;
class GamaguchiKun;
class GamaguchiKunNrvAppear;
class GamaguchiKunNrvBlowDown;
class GamaguchiKunNrvDown;
class GamaguchiKunNrvFallRun;
class GamaguchiKunNrvFallWander;
class GamaguchiKunNrvFind;
class GamaguchiKunNrvGoalKill;
class GamaguchiKunNrvHipDropSpew;
class GamaguchiKunNrvLandRun;
class GamaguchiKunNrvLandTail;
class GamaguchiKunNrvLandWander;
class GamaguchiKunNrvPressDownBlow;
class GamaguchiKunNrvPressDownPress;
class GamaguchiKunNrvReactionDamage;
class GamaguchiKunNrvReactionTail;
class GamaguchiKunNrvRecoverRun;
class GamaguchiKunNrvRecoverWander;
class GamaguchiKunNrvRun;
class GamaguchiKunNrvRunSide;
class GamaguchiKunNrvTrampled;
class GamaguchiKunNrvWander;
struct S_C_003C6F90_60;
class WalkerStateParam;
class WalkerStateWander;
class WalkerStateWanderParam;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class LiveActor; }

// 0x4 bytes, as far as is known
struct S_C_003C6F90_60
{
    u8 unk0[0x4];
};

// A walking purse that runs away from the player and spews coins when it is hit; it may hold an item instead.
// 0x94 bytes
class GamaguchiKun : public al::MapObjActor
{
public:
    GamaguchiKun(const sead::SafeString& name); // 00138A0C
    virtual void init(const al::ActorInitInfo& info); // 00138388 v04
    virtual void makeActorAppeared(); // 0013834C v10
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 00137E28 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 001378A0 v34
    virtual void control(); // 001387C0 v4C
    void appearItem(); // 0026BAA8
    void exeRunSide(); // 00138864
    bool spewCoin(); // 00138120
    bool updateBounce(f32 boundRate); // 0021384C

    s32 mAppearItemNum; // 60
    sead::Vector3f mRunSideDir; // 64
    EnemyStateBlowDown* mStateBlowDown; // 70
    WalkerStateWander* mStateWander; // 74
    sead::Vector3f mRunDir; // 78
    GamaguchiKunItemType mItemType; // 84
    u32 mPressDownMsg; // 88
    al::HitSensor* mPressDownSensor; // 8C
    CoinCharger* mCoinCharger; // 90
};

namespace al { void invalidateDrawClipping(al::LiveActor* actor); } // 0026B940
namespace al { bool isMsg61(u32 msg); } // 0026BDB4
namespace rp { void appearOneUpPopUpForward(al::LiveActor* actor, const sead::Vector3f& trans, const sead::Quatf& quat); } // 0026BDC4
namespace rp { void appearPopCoin(al::LiveActor* actor, const sead::Vector3f& trans, const sead::Vector3f& velocity); } // 0026BF78
namespace al { void setVecLength(sead::Vector3f* vec, f32 length); } // 0026BFDC
namespace rp { void appearItemFireFlower(al::LiveActor* actor, const sead::Vector3f& trans, const sead::Quatf& quat); } // 00279174
namespace rp { void appearItemPoison(al::LiveActor* actor, const sead::Vector3f& trans, const sead::Quatf& quat); } // 002CFAB4

extern GamaguchiKunNrvAppear sGamaguchiKunNrvAppear;
extern GamaguchiKunNrvFallWander sGamaguchiKunNrvFallWander;
extern GamaguchiKunNrvFallRun sGamaguchiKunNrvFallRun;
extern GamaguchiKunNrvLandWander sGamaguchiKunNrvLandWander;
extern GamaguchiKunNrvLandRun sGamaguchiKunNrvLandRun;
extern GamaguchiKunNrvLandTail sGamaguchiKunNrvLandTail;
extern GamaguchiKunNrvRecoverWander sGamaguchiKunNrvRecoverWander;
extern GamaguchiKunNrvRecoverRun sGamaguchiKunNrvRecoverRun;
extern GamaguchiKunNrvWander sGamaguchiKunNrvWander;
extern GamaguchiKunNrvRun sGamaguchiKunNrvRun;
extern GamaguchiKunNrvFind sGamaguchiKunNrvFind;
extern GamaguchiKunNrvRunSide sGamaguchiKunNrvRunSide;
extern GamaguchiKunNrvTrampled sGamaguchiKunNrvTrampled;
extern GamaguchiKunNrvReactionTail sGamaguchiKunNrvReactionTail;
extern GamaguchiKunNrvDown sGamaguchiKunNrvDown;
extern GamaguchiKunNrvPressDownPress sGamaguchiKunNrvPressDownPress;
extern GamaguchiKunNrvPressDownBlow sGamaguchiKunNrvPressDownBlow;
extern GamaguchiKunNrvHipDropSpew sGamaguchiKunNrvHipDropSpew;
extern GamaguchiKunNrvBlowDown sGamaguchiKunNrvBlowDown;
extern GamaguchiKunNrvReactionDamage sGamaguchiKunNrvReactionDamage;
extern GamaguchiKunNrvGoalKill sGamaguchiKunNrvGoalKill;
extern sead::Vector3f sGamaguchiKunCoinOffset;
extern sead::Vector3f sGamaguchiKunItemOffset;
extern sead::Vector3f sGamaguchiKunItemDir;
extern WalkerStateParam sGamaguchiKunWalkerStateParam;
extern WalkerStateWanderParam sGamaguchiKunWalkerStateWanderParam;
extern EnemyStateBlowDownParam sGamaguchiKunBlowDownParam;
