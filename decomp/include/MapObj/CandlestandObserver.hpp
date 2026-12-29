#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class CandlestandObserver;
class CandlestandObserverNrvComplete;
class ClockMapPartsNrvStandBy;
struct S_C_003CE5C8_60;
struct S_C_003CE5C8_60_10;
namespace al { class ActorInitInfo; }
namespace al { class LiveActorGroup; }

// 0x14 bytes, as far as is known
struct S_C_003CE5C8_60
{
    s32* unk0; // 0
    u8 unk4[0x8];
    s32 unkC; // C
    S_C_003CE5C8_60_10* unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_C_003CE5C8_60_10
{
    s32 unk0; // 0
};

// Turns on its switch as soon as all linked torches burn.
// 0x68 bytes
class CandlestandObserver : public al::MapObjActor
{
public:
    CandlestandObserver(const sead::SafeString& name); // 0018C630
    virtual void init(const al::ActorInitInfo& info); // 0018C4C0 v04

    al::LiveActorGroup* mCandlestandGroup; // 60
    s32 mCompleteSeType; // 64
};

extern CandlestandObserverNrvComplete sCandlestandObserverNrvComplete;
extern ClockMapPartsNrvStandBy sClockMapPartsNrvStandBy;
