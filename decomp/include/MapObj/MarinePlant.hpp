#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class MarinePlant;
class MarinePlantNrvReaction;
class MarinePlantNrvWait;
struct S_C_003C6560_64;
struct S_C_003C6560_6C;
struct S_C_003C6560_6C_10;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class LiveActor; }

// 0x14 bytes, as far as is known
struct S_C_003C6560_6C
{
    u8 unk0[0xc];
    s32 unkC; // C
    S_C_003C6560_6C_10* unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_C_003C6560_6C_10
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003C6560_64
{
    u8 unk0[0x4];
};

// A water plant that sways when it is touched and may hold a 1-Up Mushroom.
// 0x80 bytes
class MarinePlant : public al::MapObjActor
{
public:
    MarinePlant(const sead::SafeString& name); // 0012F644
    virtual void init(const al::ActorInitInfo& info); // 0012F460 v04
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0012F2A8 v34

    s32 mItemType; // 60
    s32 mAppearedItemNum; // 64
    s32 mItemNum; // 68
    bool mIsPlayerTouching; // 6C
    u8 unk6D[0x3];
    sead::Quatf mBaseQuat; // 70
};

namespace al { f32 getSklAnimFrameMax(al::LiveActor* actor, s32 index); } // 00244008
namespace al { void setSklAnimFrame(al::LiveActor* actor, s32 index, f32 frame); } // 0024AC64
namespace al { void startActionAtRandomFrame(al::LiveActor* actor, const char* actionName); } // 0026EEA8

extern MarinePlantNrvWait sMarinePlantNrvWait;
extern MarinePlantNrvReaction sMarinePlantNrvReaction;
