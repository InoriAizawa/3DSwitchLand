#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class BombHeiGenerator;
class BombHeiGeneratorNrvGenerate;
struct S_C_003CB7C0_60;
namespace al { class ActorInitInfo; }
namespace al { class LiveActorGroup; }

// 0xc bytes, as far as is known
struct S_C_003CB7C0_60
{
    s32* unk0; // 0
    u8 unk4[0x4];
    s32 unk8; // 8
};

// Sends out a Bob-omb at a fixed interval, as long as one of its group isn't in use.
// 0x6c bytes
class BombHeiGenerator : public al::MapObjActor
{
public:
    BombHeiGenerator(const sead::SafeString& name); // 00168BD8
    virtual void init(const al::ActorInitInfo& info); // 00168A64 v04

    al::LiveActorGroup* mBombHeiGroup; // 60
    s32 mBombHeiNum; // 64
    s32 mInterval; // 68
};

extern BombHeiGeneratorNrvGenerate sBombHeiGeneratorNrvGenerate;
