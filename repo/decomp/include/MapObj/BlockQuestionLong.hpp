#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class BlockQuestionLong;
class BlockQuestionLongNrvFix;
class BlockStateItem;
struct S_00146EA4;
struct S_00146EA4_0;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// 0x10 bytes, as far as is known
struct S_00146EA4
{
    S_00146EA4_0* unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
};

// 0x8 bytes, as far as is known
struct S_00146EA4_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// The question block three blocks wide; used up, it stays as a solid block.
// 0x68 bytes
class BlockQuestionLong : public al::MapObjActor
{
public:
    BlockQuestionLong(const sead::SafeString& name); // 00178A44
    virtual void init(const al::ActorInitInfo& info); // 00178860 v04
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0017872C v34
    void appearCoins(); // 0017869C

    BlockStateItem* mStateBlockItem; // 60
    s32 mHitSeInterval; // 64
};

extern u8 data_003D5C9C[];
extern BlockQuestionLongNrvFix sBlockQuestionLongNrvFix;
