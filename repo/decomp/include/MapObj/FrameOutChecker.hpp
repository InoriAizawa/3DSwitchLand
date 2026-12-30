#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class FrameOutCheckerNrvCheck;
class FrameOutCheckerNrvEnd;
class FrameOutCheckerNrvStart;
namespace al { class ActorInitInfo; }
namespace al { class ViewFrustum; }

// Kills the player who has been outside of the picture's chosen edges for 30 frames.
// 0x6c bytes
class FrameOutChecker : public al::MapObjActor
{
public:
    FrameOutChecker(const sead::SafeString& a1); // 0015C4FC
    virtual void init(const al::ActorInitInfo& info); // 0015C380 v04
    virtual void appear(); // 0015C4DC v0C
    virtual void kill(); // 0015C4D8 v14

    al::ViewFrustum* mFrustum; // 60
    s32 mFrameOutCount; // 64
    bool mIsCheckLeft; // 68
    bool mIsCheckRight; // 69
    bool mIsCheckBottom; // 6A
    u8 unk6B[0x1];
};

extern FrameOutCheckerNrvStart sFrameOutCheckerNrvStart;
extern FrameOutCheckerNrvCheck sFrameOutCheckerNrvCheck;
extern FrameOutCheckerNrvEnd sFrameOutCheckerNrvEnd;
