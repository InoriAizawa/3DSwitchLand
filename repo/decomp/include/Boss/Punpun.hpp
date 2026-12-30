#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ItemStateScale;
class ItemStateScaleParam;
class PunpunBoomerang;
class PunpunParam;
class PunpunStateBattle;
class PunpunStateDown;
namespace al { class ActorInitInfo; }
namespace al { class CameraTicket; }
namespace al { class HitSensor; }
namespace al { class JointChain; }

// 0x90 bytes
class Punpun : public al::MapObjActor
{
public:
    Punpun(const sead::SafeString& a1); // 00309DDC
    virtual void init(const al::ActorInitInfo& info); // 00309AC0 v04
    virtual void kill(); // 00309D94 v14
    virtual void calcAnim(); // 001E6840 v20
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 00309A5C v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00309A38 v34
    PunpunStateBattle* createStateBattle(const al::ActorInitInfo& info); // 0015354C
    sead::PtrArrayImpl* createBoomerangs(const al::ActorInitInfo& info, f32 distance); // 00153660
    PunpunBoomerang* createBoomerang(const al::ActorInitInfo& info, const char* name, sead::PtrArrayImpl* boomerangs, f32 distance); // 002628DC
    bool endBattleCamera(); // 00153644
    void startBattle(); // 00309A80
    void appearForDemo(); // 00309A8C
    void notifyPartnerDead(); // 00309AB8
    bool loseLife(); // 00309DBC
    bool startDefaultCamera(); // 0015380C
    bool endShellAttackCamera(); // 00153828
    bool startShellAttackCamera(); // 00153844
    void startActionWithBoomerang(const char* actionName, PunpunBoomerang* boomerang, bool isWithShadow); // 00153860
    bool tryAddCoinNum(); // 0025CC48

    PunpunStateBattle* mStateBattle; // 60
    PunpunStateDown* mStateDown; // 64
    al::JointChain* mHair; // 68
    al::CameraTicket* mDefaultCamera; // 6C
    al::CameraTicket* mShellAttackCamera; // 70
    sead::PtrArrayImpl* mBoomerangs; // 74
    PunpunParam* mParam; // 78
    s32 mLife; // 7C
    bool mIsGenerated; // 80
    u8 unk81[0x3];
    s32 mCoinNum; // 84
    ItemStateScale* mScaleState; // 88
    ItemStateScaleParam* mScaleParam; // 8C
};
