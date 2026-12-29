#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class GameCountUp;
struct S_C_003C5460_64;
struct S_C_003C5460_64_0;
class TimerClock;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// 0xc bytes, as far as is known
struct S_C_003C5460_64
{
    S_C_003C5460_64_0* unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x2c bytes, as far as is known
struct S_C_003C5460_64_0
{
    u8 unk0[0x28];
    s32 unk28; // 28
};

// The clock that gives 100 seconds or, as the small one, 10.
// 0x74 bytes
class TimerClock : public al::MapObjActor
{
public:
    TimerClock(const sead::SafeString& a1); // 0012561C
    virtual void init(const al::ActorInitInfo& info); // 00125444 v04
    virtual void initAfterPlacement(); // 00273C20 v08
    virtual void kill(); // 001255C8 v14
    virtual void startClipped(); // 0012541C v28
    virtual void endClipped(); // 001253AC v2C
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 001253D8 v34

    s32 mTime; // 60
    GameCountUp* mCountUp; // 64
    sead::Vector3f mClippingCenter; // 68
};
