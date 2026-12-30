#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Scene/IUseGoal.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class CounterMii;
class CounterTimeLimitMini;
class MysteryBoxRuleObj;
class MysteryBoxRuleObjNrvIntroduce;
class MysteryBoxRuleObjNrvWaitPlayer;
class MysteryBoxStreetPass;
class PlayerPuppet;
struct S_C_003CD6E0_68;
struct S_C_003CD6E0_68_0;
namespace al { class ActorInitInfo; }
namespace al { class LiveActor; }

// 0x4 bytes, as far as is known
struct S_C_003CD6E0_68
{
    S_C_003CD6E0_68_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_C_003CD6E0_68_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// Runs a mystery box: explains it once, counts its ten seconds down and shows whose box it is.
// 0x74 bytes
class MysteryBoxRuleObj : public al::MapObjActor, public IUseGoal
{
public:
    MysteryBoxRuleObj(const sead::SafeString& a1); // 00180D20
    virtual void init(const al::ActorInitInfo& info); // 00180B70 v04
    virtual void kill(); // 00180CE4 v14
    virtual bool isCaught(); // 00216ED0 v60
    virtual bool isShowClear() { return false; } // 00377BA0 for its second parent, v64
    virtual bool isDemoEnd() { return false; } // 00377B98 for its second parent, v68

    CounterTimeLimitMini* mTimer; // 64
    CounterMii* mStreetPassLayout; // 68
    MysteryBoxStreetPass* mStreetPass; // 6C
    PlayerPuppet* mPuppet; // 70
};

namespace rp { void stopPuppetAnim(PlayerPuppet* puppet); } // 00118CE8
namespace al { bool isDead(al::LiveActor* actor); } // 00216ED4

extern MysteryBoxRuleObjNrvIntroduce sMysteryBoxRuleObjNrvIntroduce;
extern MysteryBoxRuleObjNrvWaitPlayer sMysteryBoxRuleObjNrvWaitPlayer;
