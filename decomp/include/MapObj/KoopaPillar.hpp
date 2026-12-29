#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "MapObj/KoopaPillarItem.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class KoopaPillar;
class KoopaPillarBreakModel;
class KoopaPillarNrvWait;
struct S_C_003C6398_60;
struct S_C_003C6398_60_0;
struct S_C_003C6398_68;
struct S_C_003C6398_68_0;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class LiveActor; }

// 0x4 bytes, as far as is known
struct S_C_003C6398_60
{
    S_C_003C6398_60_0* unk0; // 0
};

// 0x1c bytes, as far as is known
struct S_C_003C6398_60_0
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

// 0x4 bytes, as far as is known
struct S_C_003C6398_68
{
    S_C_003C6398_68_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_C_003C6398_68_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// mBreakType: 0 for KoopaPillar, 1 for KoopaLavaBreakPillar, which leaves its base behind.
// 0x78 bytes
class KoopaPillar : public al::MapObjActor
{
public:
    KoopaPillar(const sead::SafeString& name); // 0012E22C
    virtual void init(const al::ActorInitInfo& info); // 0012DE10 v04
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0012DDB0 v34
    void exeBreak(); // 0012E01C

    al::LiveActor* mBaseCollision; // 60
    s32 unk64; // 64
    KoopaPillarBreakModel* mBreakModel; // 68
    KoopaPillarItem mItem; // 6C
    s32 mBreakType; // 70
    bool mIsStayAfterBreak; // 74
    u8 unk75[0x3];
};

extern KoopaPillarNrvWait sKoopaPillarNrvWait;
