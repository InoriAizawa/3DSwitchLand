#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class BlockNote;
class BlockStateNote;
class BlockStateNoteNrvDepress;
class BlockStateNoteNrvReaction;
class BlockStateNoteNrvWait;
struct S_00147D40_0;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// 0x1c bytes, as far as is known
struct S_00147D40_0
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

// A note block that the player bounces on.
// 0xa4 bytes
class BlockNote : public al::MapObjActor
{
public:
    BlockNote(const sead::SafeString& name); // 0031A818
    virtual void init(const al::ActorInitInfo& info); // 0031A64C v04
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00147D38 v34

    sead::Matrix34f mCollisionMtx; // 60
    BlockStateNote* mStateNote; // 90
    sead::Vector3f mClippingTrans; // 94
    bool mIsKeepVelocity; // A0
    u8 unkA1[0x3];
};

extern BlockStateNoteNrvWait sBlockStateNoteNrvWait;
extern BlockStateNoteNrvDepress sBlockStateNoteNrvDepress;
extern BlockStateNoteNrvReaction sBlockStateNoteNrvReaction;
