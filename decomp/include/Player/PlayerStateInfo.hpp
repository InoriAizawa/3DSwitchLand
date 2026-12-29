#pragma once

#include "Types.hpp"

class PlayerActionGraph;
class PlayerAttack;
class PlayerBindFrameCounter;
class PlayerCollision;
class PlayerFigureBlinker;
class PlayerParts;

// Answers questions about what the player is doing, mostly from the kind of the current action.
// 0x20 bytes
class PlayerStateInfo
{
public:
    PlayerStateInfo(PlayerParts* parts, PlayerActionGraph* actionGraph, PlayerCollision* collision, PlayerFigureBlinker* figureBlinker, PlayerAttack* attack); // 00196CF0
    virtual bool isOnGround(); // 0032CB2C v00
    virtual bool isBindLong(); // 0032B6AC v04
    virtual bool isJumpStart(); // 0032CB04 v08
    virtual bool isBindAction(); // 001735FC v0C
    virtual bool isBind(); // 0026EAD0 v10
    virtual bool isBlinkFigure(); // 0032CB3C v14
    virtual bool isHipDrop(); // 0032CBDC v18
    virtual bool isSwim(); // 0032CE04 v1C
    virtual bool isSwimSurface(); // 0032D368 v20
    virtual s32 vf24() { return 0; } // never called: not in the game, v24
    virtual bool isWallSlide(); // 0032CB4C v28
    virtual bool isStatue(); // 0032D0D0 v2C
    virtual bool isFallDown(); // 0032D46C v30
    virtual s32 vf34() { return 0; } // never called: not in the game, v34
    virtual bool isWaitOrMove(); // 0032D160 v38
    void update(); // 00196848

    PlayerParts* mParts; // 4
    PlayerActionGraph* mActionGraph; // 8
    PlayerCollision* mCollision; // C
    PlayerBindFrameCounter* mBindFrameCounter; // 10
    PlayerFigureBlinker* mFigureBlinker; // 14
    bool mIsJump; // 18
    bool mIsFallSlowly; // 19
    u8 unk1A[0x2];
    PlayerAttack* mAttack; // 1C
};
