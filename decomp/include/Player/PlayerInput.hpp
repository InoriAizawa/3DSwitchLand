#pragma once

#include "Math/Vector.hpp"
#include "Player/IPlayerInput.hpp"
#include "Player/IUsePlayerInputFrame.hpp"
#include "Player/PlayerInput_8.hpp"
#include "Types.hpp"

class PlayerCollision;
namespace al { class LiveActor; }

// What the player's buttons and stick mean. X and Y dash, throw and attack, L and R squat; each meaning has a flag of its own.
// 0x6c bytes
class PlayerInput : public IPlayerInput, public IUsePlayerInputFrame, public PlayerInput_8
{
public:
    PlayerInput(); // 00133D34
    virtual bool isMove(); // 00326CF4 v08
    virtual sead::Vector3f& getMoveInput(); // 00326C44 v0C
    virtual sead::Vector3f& getRawMoveInput(); // 00326CC4 v10
    virtual f32 getStickX(); // 00326CE4 v14
    virtual f32 getStickY(); // 00326CEC v18
    virtual bool isJumpTriggeredRecently(); // 00326C54 v24
    virtual bool isHoldJump(); // 00326C78 v28
    virtual bool isTriggerDash(); // 00326C4C v2C
    virtual bool isHoldDash(); // 00326C70 v30
    virtual bool isTriggerSquat(); // 00326C68 v34
    virtual bool isHoldSquat(); // 00326C9C v38
    virtual bool isTriggerStatue(); // 00326C80 v3C
    virtual bool isHoldStatue(); // 00326CAC v40
    virtual bool isTriggerThrow(); // 00326CA4 v44
    virtual bool isTriggerTailAttack(); // 00326CBC v48
    virtual bool isTriggerPaddle(); // 00326CB4 v4C
    virtual bool isHoldPaddle(); // 00326CD4 v50
    virtual bool isTriggerLR(); // 00326CCC v54
    virtual bool isHoldLR(); // 00326CDC v58
    virtual bool isActionTriggeredRecently(); // 00326C88 v5C
    virtual void resetTriggerFrames(); // 00133474 v64
    virtual void setInvalidFrame(s32 frame); // v68
    virtual s32 vf6C() { return 0; } // never called: not in the game, v6C
    virtual s32 vf70() { return 0; } // never called: not in the game, v70
    void update(const sead::Matrix34f& cameraPose); // 00133484
    bool calcStickDirs(sead::Vector3f* frontDir, sead::Vector3f* sideDir, const sead::Matrix34f& cameraPose); // 001332D4
    void snapStick(sead::Vector2f* stick); // 001330F0
    void clear(); // 001339B4
    void correctStick(sead::Vector2f* stick); // 00133A2C
    void snapStickX(sead::Vector2f* stick); // 00133B58

    bool mIsMove; // C
    u8 unkD[0x3];
    sead::Vector3f mMoveInput; // 10
    sead::Vector3f mRawMoveInput; // 1C
    sead::Vector2f mStick; // 28
    bool mIsHoldJump; // 30
    u8 unk31[0x3];
    u32 mJumpTriggerFrame; // 34
    bool mIsValidJump; // 38
    bool mIsTriggerDash; // 39
    bool mIsHoldDash; // 3A
    bool mIsTriggerSquat; // 3B
    bool mIsHoldSquat; // 3C
    bool mIsTriggerStatue; // 3D
    bool mIsHoldStatue; // 3E
    bool mIsTriggerThrow; // 3F
    bool mIsTriggerTailAttack; // 40
    bool mIsTriggerPaddle; // 41
    bool mIsHoldPaddle; // 42
    bool mIsTriggerLR; // 43
    bool mIsHoldLR; // 44
    bool mIsHoldAction; // 45
    u8 unk46[0x2];
    u32 mActionTriggerFrame; // 48
    f32 unk4C; // 4C
    f32 unk50; // 50
    s32 mInvalidFrame; // 54
    al::LiveActor* mActor; // 58
    PlayerCollision* mCollision; // 5C
    f32 mAlongWallRate; // 60
    s32 mAlongWallFrame; // 64
    bool mIsInvalidUntilOnGround; // 68
    u8 unk69[0x3];
};
