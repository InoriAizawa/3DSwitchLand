#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class Luigi;
class LuigiNrvJoy;
class LuigiNrvReaction;
class LuigiNrvSpin;
class LuigiNrvTrampled;
class LuigiNrvTurn;
class LuigiNrvWait;
struct S_C_003D2584_70;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// 0x4 bytes, as far as is known
struct S_C_003D2584_70
{
    u8 unk0[0x4];
};

// Luigi, once he is saved: looks at the player and minds being jumped on.
// 0x7c bytes
class Luigi : public al::MapObjActor
{
public:
    Luigi(const sead::SafeString& name); // 002F8998
    virtual void init(const al::ActorInitInfo& info); // 002F87D0 v04
    virtual void startClipped(); // 002F8790 v28
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 002F86EC v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 002F84F4 v34
    void onSwitchOnA(); // 002F87CC
    void onSwitchOffA(); // 002F87AC

    sead::Quatf mInitQuat; // 60
    s32 mTurnStep; // 70
    s32 mHelpSeStep; // 74
    s32 mActionType; // 78
};

extern u8 data_003D5DDC[];
extern LuigiNrvWait sLuigiNrvWait;
extern LuigiNrvJoy sLuigiNrvJoy;
extern LuigiNrvTurn sLuigiNrvTurn;
extern LuigiNrvTrampled sLuigiNrvTrampled;
extern LuigiNrvReaction sLuigiNrvReaction;
extern LuigiNrvSpin sLuigiNrvSpin;
