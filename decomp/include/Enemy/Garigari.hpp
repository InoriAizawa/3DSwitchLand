#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class Garigari;
class GarigariNrvFall;
class GarigariNrvRotateLoop;
class GarigariNrvRotateStart;
class GarigariNrvSwitchWait;
class GarigariNrvWait;
struct S_C_003D3E78_74;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// 0x4 bytes, as far as is known
struct S_C_003D3E78_74
{
    u8 unk0[0x4];
};

// The saw that rolls along a rail, cutting the floor, and falls at the end.
// 0x78 bytes
class Garigari : public al::MapObjActor
{
public:
    Garigari(const sead::SafeString& name); // 003156D8
    virtual void init(const al::ActorInitInfo& info); // 003153F4 v04
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 00315104 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00315008 v34
    virtual void control(); // 003155C4 v4C
    void updateFallVelocity(); // 0031536C
    void startByStageSwitch(); // 00315590

    f32 mMoveSpeed; // 60
    s32 mMoveTime; // 64
    s32 mStartWaitTime; // 68
    s32 mCutStartFrame; // 6C
    s32 mCutEndFrame; // 70
    s32 mCutFrame; // 74
};

extern u8 data_003D5E1C[];
extern GarigariNrvSwitchWait sGarigariNrvSwitchWait;
extern GarigariNrvWait sGarigariNrvWait;
extern GarigariNrvRotateStart sGarigariNrvRotateStart;
extern GarigariNrvRotateLoop sGarigariNrvRotateLoop;
extern GarigariNrvFall sGarigariNrvFall;
