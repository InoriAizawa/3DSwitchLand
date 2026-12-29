#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Npc/KinopioTelescopeType.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class CoinCollect;
class CoinCollectNrvThrow;
class KinopioPropeller;
class KinopioTelescope;
class KinopioTelescopeNrvAppeal;
class KinopioTelescopeNrvDisappear;
class KinopioTelescopeNrvEnd;
class KinopioTelescopeNrvHelp;
class KinopioTelescopeNrvJump;
class KinopioTelescopeNrvLand;
class KinopioTelescopeNrvPropellerFly;
class KinopioTelescopeNrvRailAppeal;
class KinopioTelescopeNrvRailWait;
class KinopioTelescopeNrvTakeOutCoinCollect;
class KinopioTelescopeNrvTakeOutSuperStar;
class KinopioTelescopeNrvWaitFound;
class KinopioTelescopeNrvWalk;
struct S_C_003CBDFC_6C;
struct S_C_003CBDFC_7C;
class SeRepeater;
namespace al { class ActorInitInfo; }
namespace al { class LiveActor; }

// 0x4 bytes, as far as is known
struct S_C_003CBDFC_6C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_003CBDFC_7C
{
    u8 unk0[0x4];
};

// A Toad far away who does something when he is found with the telescope.
// 0x84 bytes
class KinopioTelescope : public al::MapObjActor
{
public:
    KinopioTelescope(const sead::SafeString& name); // 0016E148
    virtual void init(const al::ActorInitInfo& info); // 0016DBA8 v04
    virtual void makeActorAppeared(); // 0016DA38 v10
    virtual void makeActorDead(); // 0016D804 v18
    virtual void calcAnim(); // 0016E124 v20
    bool tryChangeNerveByRailPoint(); // 0016DAB4
    void exeThrowItem(); // 002130F0

    KinopioTelescopeType mType; // 60
    f32 mJudgeRadius; // 64
    CoinCollect* mCoinCollect; // 68
    s32 mRailPointNo; // 6C
    KinopioPropeller* mPropeller; // 70
    bool mIsEmitLookAt; // 74
    u8 unk75[0x3];
    const char* mHeySeName; // 78
    s32 mHeySeTimer; // 7C
    SeRepeater* mHelpSeRepeater; // 80
};

// The propeller block a Toad wears.
// 0x70 bytes, as far as is known
class KinopioPropeller
{
public:
    KinopioPropeller(al::LiveActor* host, const al::ActorInitInfo& info); // 0016D3B4
    void rotateFast(); // 0016D254
    void rotateSlow(); // 0016D268
    void updateMtx(); // 0016D27C

    al::LiveActor* mHost; // 0
    al::LiveActor* mBlockModel; // 4
    al::LiveActor* mPropellerModel; // 8
    sead::Matrix34f mBlockMtx; // C
    sead::Matrix34f mPropellerMtx; // 3C
    bool mIsHideHead; // 6C
    u8 unk6D[0x3];
};

namespace al { s32 getRailPointArg2(al::LiveActor* actor, s32 pointNo); } // 001D2A7C
namespace al { s32 getRailPointArg6(al::LiveActor* actor, s32 pointNo); } // 001D2AC0
namespace al { f32 calcRailSectionLength(al::LiveActor* actor, s32 pointNo); } // 00336E2C

extern CoinCollectNrvThrow sCoinCollectNrvThrow;
extern KinopioTelescopeNrvWaitFound sKinopioTelescopeNrvWaitFound;
extern KinopioTelescopeNrvHelp sKinopioTelescopeNrvHelp;
extern KinopioTelescopeNrvTakeOutCoinCollect sKinopioTelescopeNrvTakeOutCoinCollect;
extern KinopioTelescopeNrvTakeOutSuperStar sKinopioTelescopeNrvTakeOutSuperStar;
extern KinopioTelescopeNrvAppeal sKinopioTelescopeNrvAppeal;
extern KinopioTelescopeNrvWalk sKinopioTelescopeNrvWalk;
extern KinopioTelescopeNrvJump sKinopioTelescopeNrvJump;
extern KinopioTelescopeNrvLand sKinopioTelescopeNrvLand;
extern KinopioTelescopeNrvRailAppeal sKinopioTelescopeNrvRailAppeal;
extern KinopioTelescopeNrvRailWait sKinopioTelescopeNrvRailWait;
extern KinopioTelescopeNrvDisappear sKinopioTelescopeNrvDisappear;
extern KinopioTelescopeNrvPropellerFly sKinopioTelescopeNrvPropellerFly;
extern KinopioTelescopeNrvEnd sKinopioTelescopeNrvEnd;
