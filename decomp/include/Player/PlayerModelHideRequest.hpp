#pragma once

#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class IUsePlayerAnimator;
class PlayerModelHideRequest;
class PlayerTailAttack;
struct S_0013DE5C;
struct S_0013E03C_28;
struct S_0013E048;
struct S_0013E068_;
struct S_0013E068__;
struct S_0013E068___0;
struct S_0013E068___18;
struct S_0013E068___18_0;
struct S_0013E068___4;
struct S_0013E068___4_0;
struct S_0013E068___8;
struct S_0013E068___C;
struct S_0013E068_____0;
struct S_0013E068_____8;
struct S_003274F8;
namespace al { class HitSensor; }

// 0x8 bytes, as far as is known
struct S_0013E068_
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0xc bytes, as far as is known
struct S_0013DE5C
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_0013E048
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x8 bytes, as far as is known
struct S_0013E068___18_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x30 bytes, as far as is known
struct S_0013E068___8
{
    s32* unk0; // 0
    u8 unk4[0x28];
    u8 unk2C; // 2C
    u8 unk2D[0x3];
};

// 0x30 bytes, as far as is known
struct S_0013E068___C
{
    s32* unk0; // 0
    u8 unk4[0x28];
    u8 unk2C; // 2C
    u8 unk2D[0x3];
};

// 0x38 bytes, as far as is known
struct S_0013E068___4_0
{
    u8 unk0[0x34];
    s32 unk34; // 34
};

// One of those who can ask for the player's model to be hidden.
// 0x10 bytes, as far as is known
class PlayerModelHideRequest
{
public:
    u8 unk0[0x4];
    bool mIsHide; // 4
    u8 unk5[0x3];
    sead::ListNode mListNode; // 8
};

// 0x13b bytes, as far as is known
struct S_0013E03C_28
{
    u8 unk0[0x13a];
    u8 unk13A; // 13A
};

// 0x18 bytes, as far as is known
struct S_0013E068___0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x18 bytes, as far as is known
struct S_0013E068_____0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x20 bytes, as far as is known
struct S_0013E068__
{
    S_0013E068___0* unk0; // 0
    S_0013E068___4* unk4; // 4
    S_0013E068___8* unk8; // 8
    S_0013E068___C* unkC; // C
    PlayerTailAttack* unk10; // 10
    u8 unk14; // 14
    u8 unk15; // 15
    u8 unk16; // 16
    u8 unk17; // 17
    S_0013E068___18* unk18; // 18
    al::HitSensor* unk1C; // 1C
};

// 0x4 bytes, as far as is known
class IUsePlayerAnimator
{
public:
    virtual s32 vf00() = 0; // v00
    virtual s32 vf04() = 0; // v04
    virtual void startAnim(const sead::SafeString& name) = 0; // v08
    virtual void setAnimRate(f32 rate) = 0; // v0C
    virtual void setAnimFrame(f32 frame) = 0; // v10
    virtual bool isAnimEnd() = 0; // v14
    virtual bool isAnim(const sead::SafeString& name) = 0; // v18
    virtual f32 getAnimFrame() = 0; // v1C
    virtual f32 getAnimFrameMax() = 0; // v20
    virtual void cancelInterp() = 0; // v24
    virtual void startSubAnim(const sead::SafeString& name) = 0; // v28
    virtual void endSubAnim() = 0; // v2C
    virtual bool isSubAnimEnd() = 0; // v30
    virtual bool isSubAnim(const sead::SafeString& name) = 0; // v34
    virtual f32 getSubAnimFrame() = 0; // v38
    virtual f32 getAnimFrameMaxByName(const sead::SafeString& name) = 0; // v3C
    virtual void startMclAnim(const sead::SafeString& name) = 0; // v40
    virtual bool isMclAnimEnd() = 0; // v44
    virtual void setBlendWeight(f32 weight0, f32 weight1, f32 weight2, f32 weight3, f32 weight4) = 0; // v48
    virtual f32 getBlendWeight(s32 index) = 0; // v4C

};

// 0x30 bytes, as far as is known
struct S_0013E068_____8
{
    u8 unk0[0x10];
    s32 unk10; // 10
    u8 unk14[0x18];
    s32 unk2C; // 2C
};

// 0x4 bytes, as far as is known
struct S_0013E068___18
{
    S_0013E068___18_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0013E068___4
{
    S_0013E068___4_0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_003274F8
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

namespace rp { void sendMsgBindEnd(al::HitSensor* receiver, al::HitSensor* sender); } // 001CBF18
namespace rp { void validatePlayerItemGet(al::HitSensor* playerSensor); } // 002691D4
