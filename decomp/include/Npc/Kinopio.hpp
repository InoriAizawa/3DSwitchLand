#pragma once

#include "Item/ItemType.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class Kinopio;
class KinopioNrvJoy;
class KinopioNrvRailMove;
class KinopioNrvRailTurn;
class KinopioNrvReaction;
class KinopioNrvScare;
class KinopioNrvSpin;
class KinopioNrvTakeOut;
class KinopioNrvTrampled;
class KinopioNrvWait;
class KinopioPropeller;
class LuigiNrvWaitSwitch;
struct S_C_003D36A0_70;
class SeRepeater;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class IUseAudioKeeper; }

// 0x4 bytes, as far as is known
struct S_C_003D36A0_70
{
    u8 unk0[0x4];
};

// Toad in a stage: waits, cheers, is scared or walks a rail, and hands out an item or turns on a switch when the player comes near.
// 0x94 bytes
class Kinopio : public al::MapObjActor
{
public:
    Kinopio(const sead::SafeString& name); // 00311CE8
    virtual void init(const al::ActorInitInfo& info); // 003115C8 v04
    virtual void calcAnim(); // 00311CC4 v20
    virtual void startClipped(); // 003115AC v28
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 00311508 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 003112DC v34
    void exeWait(); // 00311AB4

    sead::Quatf mInitQuat; // 60
    s32 mFaceStep; // 70
    s32 mItemKind; // 74
    bool mIsItemThrown; // 78
    u8 unk79[0x3];
    KinopioPropeller* mPropeller; // 7C
    bool mIsSmile; // 80
    u8 unk81[0x3];
    f32 mRailSpeed; // 84
    s32 mWaitKind; // 88
    s32 mWalkKind; // 8C
    SeRepeater* mHelpSeRepeater; // 90
};

namespace rp { void startItemAppearSe(al::IUseAudioKeeper* user, ItemType itemType, s32 kind); } // 002CD114

extern KinopioNrvWait sKinopioNrvWait;
extern KinopioNrvRailMove sKinopioNrvRailMove;
extern KinopioNrvRailTurn sKinopioNrvRailTurn;
extern KinopioNrvTakeOut sKinopioNrvTakeOut;
extern KinopioNrvJoy sKinopioNrvJoy;
extern KinopioNrvScare sKinopioNrvScare;
extern KinopioNrvTrampled sKinopioNrvTrampled;
extern KinopioNrvSpin sKinopioNrvSpin;
extern KinopioNrvReaction sKinopioNrvReaction;
extern LuigiNrvWaitSwitch sLuigiNrvWaitSwitch;
