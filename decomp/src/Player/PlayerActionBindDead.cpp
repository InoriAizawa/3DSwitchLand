#include "Player/PlayerActionBindDead.hpp"

#include "Library/Sead/TextStreamFormat.hpp"
#include "Player/PlayerActionBind.hpp"
#include "Player/PlayerActionDead.hpp"
#include "Player/PlayerAreaChecker.hpp"
#include "Player/PlayerAttack.hpp"
#include "Player/PlayerCameraPosition.hpp"
#include "Player/PlayerCollision.hpp"
#include "Player/PlayerInput.hpp"
#include "Player/PlayerModelHideRequest.hpp"
#include "Player/PlayerProperty.hpp"
#include "Player/PlayerWearBox.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void PlayerActionBindDead::setup()
{
    IUsePlayerBind* bindable = mBindable;
    bindable->cancelBind();
    PlayerActionDead::setup();
}

void PlayerActionDead::setup()
{
    s32 string[2];
    f32 x;
    f32 y;
    PlayerProperty* property = mProperty;
    property->mVelocity.x = 0.0f;
    property->mVelocity.y = 0.0f;
    property->mVelocity.z = 0.0f;
    PlayerProperty* property2 = mProperty;
    x = property2->mOppositeGravity.x;
    y = property2->mOppositeGravity.y;
    property2->mUpVec.z = property2->mOppositeGravity.z;
    property2->mUpVec.x = x;
    property2->mUpVec.y = y;
    PlayerProperty* property3 = mProperty;
    property3->mFrontVec.x = 0.0f;
    property3->mFrontVec.y = 0.0f;
    property3->mFrontVec.z = 1.0f;
    PlayerAreaChecker* areaChecker = mAreaChecker;
    s32 isInWater = areaChecker->isInWater(mProperty->mPosition);
    IUsePlayerAnimator* animator = mAnimator;
    field<s32>(((sead::SafeString*)string), 0x0) = (s32)data_003D9C3C;
    if (isInWater == 0) {
        ((sead::SafeString*)string)->mStringTop = "DieOver";
        animator->startAnim((*(sead::SafeString*)string));
    } else {
        ((sead::SafeString*)string)->mStringTop = "SwimDieOver";
        animator->startAnim((*(sead::SafeString*)string));
    }
    PlayerWearBox* wearBox = mWearBox;
    wearBox->disableWear();
    PlayerAttack* attack = mAttack;
    attack->cancel();
}

void PlayerActionDead::end()
{
    PlayerWearBox* wearBox = mWearBox;
    wearBox->enableWear();
}

PlayerActionBindDead::PlayerActionBindDead(IUsePlayerAnimator* animator, PlayerProperty* property, PlayerInput* input, PlayerCollision* collision, PlayerCameraPosition* cameraPosition, PlayerAreaChecker* areaChecker, IUsePlayerBind* bindable, PlayerWearBox* wearBox, PlayerAttack* attack)
    : PlayerActionDead(animator, property, input, collision, cameraPosition, areaChecker, wearBox, attack)
{
    mBindable = bindable;
}
