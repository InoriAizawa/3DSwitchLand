#pragma once

#include "Math/Vector.hpp"
#include "Player/PlayerActionAir.hpp"
#include "Player/PlayerActionPropeller_58.hpp"
#include "Player/PlayerActionPropeller_5C.hpp"
#include "Player/PlayerFigure.hpp"
#include "Player/PlayerPropellerState.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class PlayerActionParts;
class PlayerActionPropeller;
class PlayerInput;
class PlayerPropellerFlownFlag;
class PlayerProperty;
class PlayerVerticalLimitSkipFlag;
struct S_001721D4;
struct S_00172314__0;
struct S_00172530__0;
struct S_C_003D0ECC_68;
struct S_C_003D0ECC_70;

// 0x4 bytes, as far as is known
struct S_001721D4
{
    s32 unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_00172314__0
{
    u8 unk0[0x8];
    s32 unk8; // 8
    s32 unkC; // C
};

// 0x10 bytes, as far as is known
struct S_00172530__0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_C_003D0ECC_70
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_003D0ECC_68
{
    u8 unk0[0x4];
};

// Flying up and floating down with the propeller box; a rise is possible once until the player lands.
// 0x7c bytes, as far as is known
class PlayerActionPropeller : public PlayerActionAir, public PlayerActionPropeller_58, public PlayerActionPropeller_5C
{
public:
    SEAD_RTTI_OVERRIDE(PlayerActionPropeller, PlayerActionAir);
    PlayerActionPropeller(PlayerActionParts* parts, PlayerActionFlag_4* a2, PlayerVerticalLimitSkipFlag* propeller, PlayerPropellerFlownFlag* flownFlag); // 001B79A4
    virtual void move(); // 001B755C v10
    virtual void setup(); // 001B74D0 v14
    virtual void end(); // 001B7968 v18
    virtual void updateFront(); // 00279A48 v1C
    virtual f32 getGravityAccel(); // 0032E978 v20
    virtual f32 getMaxFallSpeed(); // 0032E980 v24
    virtual f32 getBrakeRate(); // 0032EA18 v28
    virtual bool isEnableCancel(); // v30
    virtual bool isFlying(); // v34
    virtual bool isRise(); // v38
    virtual bool isFloat(); // v3C
    void holdRiseSe(); // 001B729C
    bool updateRise(); // 001B7330

    PlayerVerticalLimitSkipFlag* mPropeller; // 60
    PlayerPropellerFlownFlag* mFlownFlag; // 64
    u32 mRiseFrame; // 68
    PlayerPropellerState mState; // 6C
    u32 mSoundFrame; // 70
    f32 mGravityAccel; // 74
    bool mIsHoldJump; // 78
    bool mIsFlying; // 79
    u8 unk7A[0x2];
};

namespace rp { void scaleVelocityDir(sead::Vector3f* velocity, const sead::Vector3f& dir, f32 rate); } // 00172134
namespace rp { f32 getPlayerFigureScale(PlayerFigure* figure); } // 001721D4
namespace rp { bool isPlayerInputBack(const sead::Vector3f& input, const sead::Vector3f& front); } // 001721F0
namespace rp { bool isPlayerInputBack(PlayerInput* input, PlayerProperty* property, const sead::Vector3f& front); } // 00172230
namespace rp { void turnPlayerFrontToInput(PlayerProperty* property, PlayerInput* input); } // 00172314
namespace rp { void blendPlayerFrontToInput(PlayerProperty* property, PlayerInput* input, f32 rate); } // 00172530
namespace al { void normalize(sead::Vector3f* vec); } // 00279AB4
