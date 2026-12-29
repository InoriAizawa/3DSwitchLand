#pragma once

#include "Player/PlayerModelHideRequest.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class PlayerAnimFrameCtrl;
class PlayerModelHolder;
namespace al { class LiveActor; }

// Starts the same animation on the player's actor and on the model of the current figure. A sub animation covers the main one until it ends.
// 0x2c bytes
class PlayerAnimator : public IUsePlayerAnimator
{
public:
    PlayerAnimator(al::LiveActor* a1, PlayerModelHolder* a2); // 0014F54C
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual void startAnim(const sead::SafeString& name); // 0014F480 v08
    virtual void setAnimRate(f32 rate); // 0014F0E8 v0C
    virtual void setAnimFrame(f32 frame); // 0014F168 v10
    virtual bool isAnimEnd(); // 0032C700 v14
    virtual bool isAnim(const sead::SafeString& name); // 00327FA0 v18
    virtual f32 getAnimFrame(); // 0032C734 v1C
    virtual f32 getAnimFrameMax(); // 00327F64 v20
    virtual void cancelInterp(); // 0014F2EC v24
    virtual void startSubAnim(const sead::SafeString& name); // 0014F1E8 v28
    virtual void endSubAnim(); // 0014F008 v2C
    virtual bool isSubAnimEnd(); // 00327EBC v30
    virtual bool isSubAnim(const sead::SafeString& name); // 003280B4 v34
    virtual f32 getSubAnimFrame(); // 00327F70 v38
    virtual f32 getAnimFrameMaxByName(const sead::SafeString& name); // 00327EE4 v3C
    virtual void startMclAnim(const sead::SafeString& name); // 0014F2B0 v40
    virtual bool isMclAnimEnd(); // 00327F78 v44
    virtual void setBlendWeight(f32 weight0, f32 weight1, f32 weight2, f32 weight3, f32 weight4); // 0014F268 v48
    virtual f32 getBlendWeight(s32 index); // 003280A8 v4C
    void update(); // 0014F310

    al::LiveActor* mActor; // 4
    PlayerModelHolder* mModelHolder; // 8
    bool mIsExistModelAnim; // C
    bool mIsExistMclAnim; // D
    u8 unkE[0x2];
    PlayerAnimFrameCtrl* mAnimFrameCtrl; // 10
    bool mIsPlayingSubAnim; // 14
    bool mIsUseReverseAnim; // 15
    bool mIsSetBlendWeight; // 16
    u8 unk17[0x1];
    f32 mBlendWeight[5]; // 18
};
