#include "Player/PlayerActionStatue.hpp"

#include "Math/Vector.hpp"
#include "Player/IUsePlayerHipDropLand.hpp"
#include "Player/PlayerActionSquat.hpp"
#include "Player/PlayerActionSwimDive.hpp"
#include "Player/PlayerAreaChecker.hpp"
#include "Player/PlayerCollision.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerDamageInvalidTimer.hpp"
#include "Player/PlayerInput.hpp"
#include "Player/PlayerModelHideRequest.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerProperty.hpp"
#include "Player/PlayerSound.hpp"
#include "Player/PlayerStatue.hpp"
#include "Player/PlayerVerticalLimitSkipFlag.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void PlayerActionStatue::moveCollision()
{
    PlayerActionParts* parts = mParts;
    rp::movePlayerCollision(parts->mCollision, parts->mProperty);
}

void PlayerActionStatue::setup()
{
    s32 string[3];
    PlayerVerticalLimitSkipFlag* verticalLimitSkipFlag = mVerticalLimitSkipFlag;
    verticalLimitSkipFlag->on();
    mState = 1;
    mStateFrame = 0;
    PlayerProperty* property = mParts->mProperty;
    property->mVelocity.x = 0.0f;
    property->mVelocity.y = 0.0f;
    property->mVelocity.z = 0.0f;
    PlayerStatue* statue = mStatue;
    statue->appear();
    PlayerDamageInvalidTimer* damageInvalidTimer = mDamageInvalidTimer;
    damageInvalidTimer->invalidateStatue();
    IUsePlayerAnimator* animator = mParts->mAnimator;
    new (((sead::SafeString*)string)) sead::SafeString("WaitStatue");
    animator->startAnim((*(sead::SafeString*)string));
    mIsLanded = false;
    mIsInWater = false;
    mIsFallOff = false;
}

void PlayerActionStatue::move()
{
    s32 string2[2];
    s32 string[2];
    s32 state = mState;
    if (state == 1) {
        PlayerConst* playerConst = rp::getPlayerConst();
        if (mStateFrame == 0) {
            PlayerStatue* statue = mStatue;
            statue->startAction("Transform");
        }
        u32 statueTransformFrame = playerConst->getStatueTransformFrame();
        if ((u32)mStateFrame < statueTransformFrame) goto L4D;
    } else {
        if (state == 2) {
            updateFall();
            goto L4D;
        }
        if (state != 3) goto L4D;
        PlayerConst* playerConst2 = rp::getPlayerConst();
        u32 statueSignFrame = playerConst2->getStatueSignFrame();
        if ((s32)statueSignFrame == mStateFrame) {
            PlayerSound* sound = mParts->mSound;
            new (((sead::SafeString*)string)) sead::SafeString("SePmTurnBackStatueSign");
            sound->startSe((*(sead::SafeString*)string));
            PlayerStatue* statue2 = mStatue;
            statue2->startAction("Timer");
        }
        PlayerCollision* collision = mParts->mCollision;
        if (collision->isOnGround()) goto L4D;
        PlayerInput* input = mParts->mInput;
        if (!input->isHoldStatue()) {
            mIsFallOff = true;
            goto L4D;
        }
    }
    startFall();
L4D:;
    PlayerCollision* collision2 = mParts->mCollision;
    if (!collision2->isOnGround()) {
        mIsLanded = false;
    } else if (!mIsLanded) {
        PlayerSound* sound2 = mParts->mSound;
        new (((sead::SafeString*)string2)) sead::SafeString("SePmStatueLand");
        sound2->startSe((*(sead::SafeString*)string2));
        mIsLanded = true;
    }
    mStateFrame++;
}

void PlayerActionStatue::updateFall()
{
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    PlayerAreaChecker* areaChecker = mAreaChecker;
    PlayerProperty* property = mParts->mProperty;
    if (!mIsInWater) {
        if (areaChecker->isInWater(property->mPosition)) {
            PlayerProperty* property2 = mParts->mProperty;
            f32 x5 = -property2->mUpVec.x;
            f32 x6 = -property2->mUpVec.y;
            vector2.z = -property2->mUpVec.z;
            vector2.x = x5;
            vector2.y = x6;
            PlayerConst* playerConst = rp::getPlayerConst();
            vector.setMul(vector2, playerConst->getStatueSwimFallSpeed());
            property2->mVelocity = vector;
            mIsInWater = true;
        }
    } else if (!areaChecker->isInWater(property->mPosition)) {
        PlayerProperty* property3 = mParts->mProperty;
        f32 x14 = -property3->mUpVec.y;
        f32 x15 = -property3->mUpVec.z;
        vector4.x = -property3->mUpVec.x;
        vector4.y = x14;
        vector4.z = x15;
        PlayerConst* playerConst2 = rp::getPlayerConst();
        vector3.setMul(vector4, playerConst2->getHipDropSpeed());
        property3->mVelocity = vector3;
        mIsInWater = false;
    }
    PlayerCollision* collision = mParts->mCollision;
    if (collision->isOnGround()) {
        PlayerProperty* property4 = mParts->mProperty;
        vector5.setMul(property4->mGravity, 10.0f);
        property4->mVelocity = vector5;
        IUsePlayerHipDropLand* hipDropListener = mHipDropListener;
        hipDropListener->onHipDropLand();
        PlayerStatue* statue = mStatue;
        statue->startAction("Land");
        mState = 3;
        mStateFrame = 0;
    }
}

void PlayerActionStatue::end()
{
    s32 string2[2];
    s32 string[3];
    PlayerVerticalLimitSkipFlag* verticalLimitSkipFlag = mVerticalLimitSkipFlag;
    verticalLimitSkipFlag->off();
    PlayerStatue* statue = mStatue;
    if (!statue->isDead()) {
        PlayerStatue* statue2 = mStatue;
        statue2->emitEffect("Transform");
        PlayerStatue* statue3 = mStatue;
        statue3->kill();
        PlayerSound* sound = mParts->mSound;
        new (((sead::SafeString*)string)) sead::SafeString("SePmTurnBackStatue");
        sound->startSe((*(sead::SafeString*)string));
    }
    PlayerDamageInvalidTimer* damageInvalidTimer = mDamageInvalidTimer;
    damageInvalidTimer->validateStatue();
    PlayerSound* sound2 = mParts->mSound;
    new (((sead::SafeString*)string2)) sead::SafeString("SePvDummyForVoiceStop");
    sound2->startSe((*(sead::SafeString*)string2));
}

void PlayerActionStatue::startFall()
{
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    PlayerAreaChecker* areaChecker = mAreaChecker;
    bool v = areaChecker->isInWater(mParts->mProperty->mPosition);
    PlayerProperty* property = mParts->mProperty;
    if (!v) {
        f32 x5 = -property->mUpVec.z;
        f32 x6 = -property->mUpVec.y;
        vector2.x = -property->mUpVec.x;
        vector2.y = x6;
        vector2.z = x5;
        PlayerConst* playerConst = rp::getPlayerConst();
        vector.setMul(vector2, playerConst->getHipDropSpeed());
        property->mVelocity = vector;
        mIsInWater = false;
    } else {
        f32 x10 = -property->mUpVec.y;
        f32 x11 = -property->mUpVec.z;
        vector4.x = -property->mUpVec.x;
        vector4.y = x10;
        vector4.z = x11;
        PlayerConst* playerConst2 = rp::getPlayerConst();
        vector3.setMul(vector4, playerConst2->getStatueSwimFallSpeed());
        property->mVelocity = vector3;
        mIsInWater = true;
    }
    mState = 2;
    mStateFrame = 0;
}

PlayerActionStatue::PlayerActionStatue(PlayerActionParts* parts, PlayerStatue* statue, PlayerDamageInvalidTimer* damageInvalidTimer, PlayerVerticalLimitSkipFlag* verticalLimitSkipFlag, PlayerAreaChecker* areaChecker)
{
    mParts = parts;
    mStatue = statue;
    mDamageInvalidTimer = damageInvalidTimer;
    void* p = operator new(4);
    if (p) field<s32>(p, 0x0) = (s32)data_003D0FA8;
    mHipDropListener = (IUsePlayerHipDropLand*)p;
    mIsLanded = false;
    mState = 0;
    mStateFrame = 0;
    mIsInWater = false;
    mVerticalLimitSkipFlag = verticalLimitSkipFlag;
    mAreaChecker = areaChecker;
}
