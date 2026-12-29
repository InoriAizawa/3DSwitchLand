#include "Player/PlayerActionFallDown.hpp"

#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/MakeQuat.hpp"
#include "Library/Scene/Scene.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionSwimDive.hpp"
#include "Player/PlayerCollision.hpp"
#include "Player/PlayerGravityAdd.hpp"
#include "Player/PlayerModelHideRequest.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerProperty.hpp"
#include "Player/PlayerSound.hpp"
#include "Player/PlayerWearBox.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void PlayerActionFallDown::moveCollision()
{
    PlayerCollision* collision = mParts->mCollision;
    collision->moveInAirNoGround();
}

void PlayerActionFallDown::setup()
{
    s32 string5[2];
    s32 string4[2];
    s32 string3[2];
    sead::Matrix34f matrix;
    s32 string2[2];
    s32 string[2];
    sead::Vector3f vector;
    sead::Quatf quatf;
    s32 v7;
    PlayerSound* sound = mParts->mSound;
    new (((sead::SafeString*)string2)) sead::SafeString("SePvFallDown");
    sound->startSe((*(sead::SafeString*)string2));
    PlayerSound* sound2 = mParts->mSound;
    new (((sead::SafeString*)string4)) sead::SafeString("SeSyLastDamage");
    sound2->startSe((*(sead::SafeString*)string4));
    PlayerWearBox* wearBox = mWearBox;
    wearBox->disableWear();
    IUsePlayerAnimator* animator = mParts->mAnimator;
    new (((sead::SafeString*)string5)) sead::SafeString("WallKeep");
    if (!animator->isAnim((*(sead::SafeString*)string5))) {
        IUsePlayerAnimator* animator2 = mParts->mAnimator;
        new (((sead::SafeString*)string)) sead::SafeString("WallSlideR");
        if (!animator2->isAnim((*(sead::SafeString*)string))) {
            IUsePlayerAnimator* animator3 = mParts->mAnimator;
            new (((sead::SafeString*)string3)) sead::SafeString("WallSlideL");
            v7 = animator3->isAnim((*(sead::SafeString*)string3));
            if (v7 == 0) goto L3C;
        }
    }
    v7 = 1;
L3C:;
    if (v7 != 0) {
        vector.x = 0.0f;
        vector.y = 1.0f;
        vector.z = 0.0f;
        makeQuat(&quatf, &vector, 3.1415927f);
        makeRotation(&matrix, &quatf);
        v7 = (s32)&mParts->mProperty->mModelLocalMtx;
        copyMatrix((sead::Matrix34f*)v7, &matrix);
    }
}

void PlayerActionFallDown::move()
{
    rp::addPlayerGravity(mParts->mProperty);
}

void PlayerActionFallDown::end()
{
    PlayerWearBox* wearBox = mWearBox;
    wearBox->enableWear();
    copyMatrix(&mParts->mProperty->mModelLocalMtx, &sIdentityMatrix34);
}

PlayerActionFallDown::PlayerActionFallDown(PlayerActionParts* parts, PlayerWearBox* wearBox)
{
    mParts = parts;
    mWearBox = wearBox;
}
