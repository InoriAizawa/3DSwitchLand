#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class BlockBrick;
class GroundRiserAttachment;
class GroundRiserAttachmentNrvAppear;
class GroundRiserAttachmentNrvFall;
class GroundRiserAttachmentNrvRise;
class GroundRiserAttachmentNrvRiseEnd;
class GroundRiserAttachmentNrvTop;
class GroundRiserAttachmentNrvWait;
class GroundRiserAttachmentNrvWaitBlock;
struct S_C_003CFA28_C0;
struct S_C_003CFA28_C0_0;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class LiveActor; }

// 0x58 bytes, as far as is known
struct S_C_003CFA28_C0
{
    S_C_003CFA28_C0_0* unk0; // 0
    u8 unk4[0x50];
    s8 unk54; // 54
    u8 unk55[0x3];
};

// 0x8 bytes, as far as is known
struct S_C_003CFA28_C0_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// A propeller on a lift: each stroke of the player's tail turns it and lifts the ground it is fixed to. It can be hidden in a brick block.
// 0xc8 bytes
class GroundRiserAttachment : public al::MapObjActor
{
public:
    GroundRiserAttachment(const sead::SafeString& name); // 0019D1FC
    virtual void init(const al::ActorInitInfo& info); // 0019CC98 v04
    virtual void calcAnim(); // 0019D14C v20
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0019CB60 v34
    virtual void control(); // 0019CFC8 v4C
    bool updateGround(); // 00212818

    sead::Vector3f mOffset; // 60
    f32 mInitPosY; // 6C
    f32 mRiseHeight; // 70
    f32 mRiseSpeed; // 74
    f32 mRotateSpeed; // 78
    f32 unk7C; // 7C
    f32 unk80; // 80
    f32 unk84; // 84
    s32 mHitFrame; // 88
    sead::Matrix34f mCollisionMtx; // 8C
    al::LiveActor* mGround; // BC
    BlockBrick* mBlock; // C0
    bool mIsDotCoin; // C4
    bool mIsFirstLift; // C5
    u8 unkC6[0x2];
};

extern GroundRiserAttachmentNrvWaitBlock sGroundRiserAttachmentNrvWaitBlock;
extern GroundRiserAttachmentNrvAppear sGroundRiserAttachmentNrvAppear;
extern GroundRiserAttachmentNrvWait sGroundRiserAttachmentNrvWait;
extern GroundRiserAttachmentNrvRise sGroundRiserAttachmentNrvRise;
extern GroundRiserAttachmentNrvRiseEnd sGroundRiserAttachmentNrvRiseEnd;
extern GroundRiserAttachmentNrvTop sGroundRiserAttachmentNrvTop;
extern GroundRiserAttachmentNrvFall sGroundRiserAttachmentNrvFall;
