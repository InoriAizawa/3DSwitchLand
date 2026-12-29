#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class GameCountUp;
class ItemCountUpTimer;
class ItemCountUpTimerNrvAppear;
struct S_C_003CDD28_60;
struct S_C_003CDD28_60_0;
namespace al { class ActorInitInfo; }

// 0xc bytes, as far as is known
struct S_C_003CDD28_60
{
    S_C_003CDD28_60_0* unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x2c bytes, as far as is known
struct S_C_003CDD28_60_0
{
    u8 unk0[0x28];
    s32 unk28; // 28
};

// The small clock that comes out of something and adds ten seconds.
// 0x80 bytes
class ItemCountUpTimer : public al::MapObjActor
{
public:
    ItemCountUpTimer(const sead::SafeString& name); // 00186164
    virtual void init(const al::ActorInitInfo& info); // 00185ED8 v04
    virtual void appear(); // 00185F94 v0C

    GameCountUp* mCountUp; // 60
    sead::Quatf mStartQuat; // 64
    sead::Vector3f mStartTrans; // 74
};

extern ItemCountUpTimerNrvAppear sItemCountUpTimerNrvAppear;
