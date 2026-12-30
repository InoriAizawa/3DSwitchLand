#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class IUsePlayerTailAttack;
class PlayerAnimator;
class PlayerCollision;
class PlayerFigureStatus;
class PlayerInput;
class PlayerStandUpChecker;
class PlayerTailAttack;
struct S_00162930_0;
struct S_00162930__0;
struct S_00162930___;
struct S_00162930___14;
struct S_00162930___14_0;
struct S_00162930___8;
struct S_00162930_____4;
struct S_00162930_____8;
struct S_00162CF8_4;
struct S_00162CF8_8;
struct S_00162CF8_8_0;
struct S_001758F4_0;
struct S_001758F4_0_0;
struct S_001758F4_10;
struct S_001758F4_14;
struct S_001758F4_14_0;
struct S_001758F4_20;
struct S_001758F4_4;
struct S_001758F4_8;
struct S_001758F4_8_0;

// 0x1c bytes, as far as is known
struct S_00162930__0
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

// 0x8 bytes, as far as is known
struct S_00162930___
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_00162930_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_00162CF8_4
{
    const char* unk0; // 0
};

// 0x38 bytes, as far as is known
struct S_00162CF8_8_0
{
    u8 unk0[0x34];
    s32 unk34; // 34
};

// 0x4c bytes, as far as is known
struct S_001758F4_8_0
{
    u8 unk0[0x48];
    s32 unk48; // 48
};

// 0x38 bytes, as far as is known
struct S_001758F4_0_0
{
    u8 unk0[0x34];
    s32 unk34; // 34
};

// 0x28 bytes, as far as is known
struct S_001758F4_14_0
{
    u8 unk0[0x24];
    s32 unk24; // 24
};

// 0x24 bytes, as far as is known
struct S_00162930_____8
{
    u8 unk0[0x18];
    sead::Vector3f unk18; // 18
};

// 0x24 bytes, as far as is known
struct S_00162930___14_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
    u8 unk14[0xc];
    s32 unk20; // 20
};

// The tail attack of the raccoon figures; a press shortly before the next one is possible is kept.
// 0x28 bytes, as far as is known
class PlayerTailAttack
{
public:
    PlayerTailAttack(PlayerAnimator* animator, IUsePlayerTailAttack* sensor, PlayerInput* input, PlayerFigureStatus* figureStatus, PlayerStandUpChecker* standUpChecker, PlayerCollision* collision); // 00175CAC
    void update(); // 00175910
    void cancel(); // 00175BCC
    void validate(); // 00175CA0
    void invalidate(); // 001758F4
    bool isAttacking(); // 0032AE14

    PlayerAnimator* mAnimator; // 0
    IUsePlayerTailAttack* mSensor; // 4
    PlayerInput* mInput; // 8
    PlayerFigureStatus* mFigureStatus; // C
    PlayerStandUpChecker* mStandUpChecker; // 10
    PlayerCollision* mCollision; // 14
    bool mIsValid; // 18
    u8 unk19[0x3];
    const char* mNextAnimName; // 1C
    u32 mFrameSinceAttack; // 20
    bool mIsReserved; // 24
    u8 unk25[0x3];
};

// 0x4 bytes, as far as is known
struct S_00162CF8_8
{
    S_00162CF8_8_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001758F4_20
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_001758F4_8
{
    S_001758F4_8_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001758F4_0
{
    S_001758F4_0_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001758F4_10
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001758F4_14
{
    S_001758F4_14_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001758F4_4
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00162930_____4
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00162930___8
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00162930___14
{
    S_00162930___14_0* unk0; // 0
};
