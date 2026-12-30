#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class JumpFlipBoardNrvFlip;
class JumpFlipBoardNrvWait;
class KeyMoveAndFallPartsNrvStandBy;
namespace al { class ActorInitInfo; }

// Flips over whenever the player jumps.
// 0x90 bytes
class JumpFlipBoard : public al::MapObjActor
{
public:
    JumpFlipBoard(const sead::SafeString& name); // 0014187C
    virtual void init(const al::ActorInitInfo& info); // 0014175C v04
    void updateRotate(); // 00141684

    sead::Quatf mStartQuat; // 60
    sead::Vector3f mShadowSize; // 70
    sead::Vector3f mShadowOffset; // 7C
    f32 mRotateDegree; // 88
    bool mIsFlipped; // 8C
    bool mIsExistRotateJoint; // 8D
    u8 unk8E[0x2];
};

extern JumpFlipBoardNrvWait sJumpFlipBoardNrvWait;
extern JumpFlipBoardNrvFlip sJumpFlipBoardNrvFlip;
extern KeyMoveAndFallPartsNrvStandBy sKeyMoveAndFallPartsNrvStandBy;
