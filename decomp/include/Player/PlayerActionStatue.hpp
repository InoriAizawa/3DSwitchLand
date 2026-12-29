#pragma once

#include "Player/PlayerActionConditionActionCancelMove.hpp"
#include "Player/PlayerActionConditionActionEndFall.hpp"
#include "Player/PlayerParts.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class IUsePlayerHipDropLand;
class PlayerActionParts;
class PlayerActionStatue;
class PlayerAreaChecker;
class PlayerDamageInvalidTimer;
class PlayerStatue;
class PlayerVerticalLimitSkipFlag;
struct S_C_003D0894_1C;
struct S_C_003D0894_2C;

// 0x4 bytes, as far as is known
struct S_C_003D0894_2C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_003D0894_1C
{
    s32* unk0; // 0
};

// Turned to stone: first the change, then the fall, then waiting on the ground until the button is let go.
// 0x38 bytes, as far as is known
class PlayerActionStatue : public PlayerAction, public IUsePlayerActionEnd, public IUsePlayerActionCancel
{
public:
    SEAD_RTTI_OVERRIDE(PlayerActionStatue, PlayerAction);
    PlayerActionStatue(PlayerActionParts* parts, PlayerStatue* statue, PlayerDamageInvalidTimer* damageInvalidTimer, PlayerVerticalLimitSkipFlag* verticalLimitSkipFlag, PlayerAreaChecker* areaChecker); // 001A79B4
    virtual bool isEnd(); // v08
    virtual void moveCollision(); // 001A73C0 v0C
    virtual void move(); // 001A7484 v10
    virtual void setup(); // 001A73D0 v14
    virtual void end(); // 001A77C8 v18
    virtual bool isEnableCancel(); // v1C
    virtual s32 vf20() { return 0; } // never called: not in the game, v20
    void updateFall(); // 001A7634
    void startFall(); // 001A78C0

    PlayerActionParts* mParts; // C
    PlayerStatue* mStatue; // 10
    PlayerDamageInvalidTimer* mDamageInvalidTimer; // 14
    u8 unk18[0x4];
    IUsePlayerHipDropLand* mHipDropListener; // 1C
    bool mIsLanded; // 20
    u8 unk21[0x3];
    PlayerVerticalLimitSkipFlag* mVerticalLimitSkipFlag; // 24
    s32 mState; // 28
    s32 mStateFrame; // 2C
    PlayerAreaChecker* mAreaChecker; // 30
    bool mIsInWater; // 34
    bool mIsFallOff; // 35
    u8 unk36[0x2];
};

extern u8 data_003D0FA8[];
