#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class GeneratorBoxHop;
class GeneratorBoxHopChildNrvAppear;
class GeneratorBoxHopChildNrvDisappear;
class GeneratorBoxHopNrvEmpty;
class GeneratorBoxHopNrvRecover;
class GeneratorBoxHopNrvTimeUp;
class GeneratorBoxHopNrvWait;
struct S_0025FA38;
struct S_C_003CA508_60;
struct S_C_003CA508_60_10;
struct S_C_003CA508_68;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class LiveActorGroup; }

// 0x4 bytes, as far as is known
struct S_C_003CA508_68
{
    u8 unk0[0x4];
};

// 0x14 bytes, as far as is known
struct S_C_003CA508_60
{
    s32* unk0; // 0
    u8 unk4[0x8];
    s32 unkC; // C
    S_C_003CA508_60_10* unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_C_003CA508_60_10
{
    S_0025FA38* unk0; // 0
};

// A box that sends out one of its small boxes to its place each time it is hit; they all vanish when the time is up.
// 0x84 bytes
class GeneratorBoxHop : public al::MapObjActor
{
public:
    GeneratorBoxHop(const sead::SafeString& a1); // 0015D014
    virtual void init(const al::ActorInitInfo& info); // 0015CCA4 v04
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0015C9E4 v34
    virtual void control(); // 0015CF88 v4C

    al::LiveActorGroup* mChildGroup; // 60
    s32 mChildNum; // 64
    s32 mAppearNum; // 68
    s32 mLimitTime; // 6C
    s32 mTimer; // 70
    s32 unk74; // 74
    sead::Vector3f mClippingCenter; // 78
};

namespace rp { s32 getGenerateChildArg0(const al::ActorInitInfo& info, s32 index); } // 001DE7C4

extern GeneratorBoxHopNrvWait sGeneratorBoxHopNrvWait;
extern GeneratorBoxHopNrvTimeUp sGeneratorBoxHopNrvTimeUp;
extern GeneratorBoxHopNrvEmpty sGeneratorBoxHopNrvEmpty;
extern GeneratorBoxHopNrvRecover sGeneratorBoxHopNrvRecover;
extern GeneratorBoxHopChildNrvAppear sGeneratorBoxHopChildNrvAppear;
extern GeneratorBoxHopChildNrvDisappear sGeneratorBoxHopChildNrvDisappear;
