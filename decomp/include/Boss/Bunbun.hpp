#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class BunbunParam;
class BunbunStateBattleBase;
class ItemStateScale;
class ItemStateScaleParam;
class PlayerPuppet;
namespace al { class ActorInitInfo; }
namespace al { class CameraTicket; }
namespace al { class HitSensor; }
namespace al { class LiveActorGroup; }

// Boom Boom: the demo of its appearance, two rounds of battle and its death.
// 0xf0 bytes
class Bunbun : public al::MapObjActor
{
public:
    Bunbun(const sead::SafeString& name); // 00303E6C
    virtual void init(const al::ActorInitInfo& info); // 0030381C v04
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 003036E4 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00303620 v34
    virtual void control(); // 00303E14 v4C
    void startReactionFireBall(); // 00148A5C
    void startScaleReaction(); // 0025C124
    void startKouraAttackCamera(); // 003037A4
    void endKouraAttackCamera(); // 003037E4
    bool isLifeZero(); // 00374CF0
    bool isUseMiniGameBgm(); // 002535F4
    void notifyPartnerDead(); // 00303598
    void startBattle(); // 0030376C
    void appearForDemo(); // 00303778
    void endKouraAttack(); // 003037E0
    void exeDie(); // 00303C90
    s32 getBgmType(); // 00374D00

    PlayerPuppet* mPlayerPuppet; // 60
    al::CameraTicket* mDemoCamera; // 64
    al::CameraTicket* mDefaultCamera; // 68
    al::CameraTicket* mShellAttackCamera; // 6C
    BunbunStateBattleBase* mStateBattle1st; // 70
    BunbunStateBattleBase* mStateBattle2nd; // 74
    BunbunParam* mParam; // 78
    sead::Matrix34f mWallHitMtx; // 7C
    sead::Matrix34f mSideWallHitMtx; // AC
    al::LiveActorGroup* mShellTracks; // DC
    bool mIsGenerated; // E0
    bool mIsPartnerDead; // E1
    bool mIsShortDemo; // E2
    u8 unkE3[0x1];
    s32 mBgmType; // E4
    ItemStateScale* mScaleState; // E8
    ItemStateScaleParam* mScaleParam; // EC
};
