#include "Player/PlayerActionHipDrop.hpp"

#include "Math/Vector.hpp"
#include "Player/IUsePlayerHipDropLand.hpp"
#include "Player/PlayerActionHipDropState.hpp"
#include "Player/PlayerActionStatue.hpp"
#include "Player/PlayerCollision.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerInput.hpp"
#include "Player/PlayerModelHideRequest.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerProperty.hpp"
#include "Player/PlayerVerticalLimitSkipFlag.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void PlayerActionHipDrop::startDrop()
{
    sead::Vector3f downDir;
    sead::Vector3f dropVelocity;
    s32 actionName[3];
    IUsePlayerAnimator* animator = mAnimator;
    new (((sead::SafeString*)actionName)) sead::SafeString("HipDrop");
    animator->startAnim((*(sead::SafeString*)actionName));
    PlayerProperty* property = mProperty;
    f32 x5 = -property->mUpVec.z;
    f32 x6 = -property->mUpVec.y;
    downDir.x = -property->mUpVec.x;
    downDir.y = x6;
    downDir.z = x5;
    PlayerConst* playerConst = rp::getPlayerConst();
    dropVelocity.setMul(downDir, playerConst->getHipDropSpeed());
    property->mVelocity = dropVelocity;
    mState = cPlayerActionHipDropState_Drop;
    mStateFrame = 0;
}

void PlayerActionHipDrop::moveCollision()
{
    s32 actionName[3];
    s32 isLandGround;
    PlayerCollision* collision = mCollision;
    bool isOnGround = collision->isOnGround();
    if (isOnGround) {
        IUsePlayerAnimator* animator = mAnimator;
        new (((sead::SafeString*)actionName)) sead::SafeString("HipDropLand");
        bool v3 = animator->isAnim((*(sead::SafeString*)actionName));
        if (v3) {
            isLandGround = 1;
            goto L16;
        }
    }
    isLandGround = 0;
L16:;
    PlayerCollision* collision2 = mCollision;
    s32 v6 = field<s32>(collision2, 0x0);
    ((void (*)(s32))(isLandGround != 0 ? field<s32>(v6, 0x10) : field<s32>(v6, 0x8)))((s32)collision2);
}

void PlayerActionHipDrop::setup()
{
    PlayerVerticalLimitSkipFlag* verticalLimitSkipFlag = mVerticalLimitSkipFlag;
    verticalLimitSkipFlag->on();
    mState = cPlayerActionHipDropState_Start;
    mStateFrame = 0;
}

void PlayerActionHipDrop::move()
{
    s32 actionName2[2];
    s32 actionName[2];
    sead::Vector3f downDir;
    sead::Vector3f landVelocity;
    IUsePlayerAnimator* animator2;
    PlayerActionHipDropState state = mState;
    if (state != cPlayerActionHipDropState_Start) {
        if (state != cPlayerActionHipDropState_Drop) {
            if (state != cPlayerActionHipDropState_Land) goto L67;
            PlayerCollision* collision2 = mCollision;
            if (!collision2->isOnGround()) {
                PlayerInput* input = mInput;
                if (input->isHoldStatue()) goto L61;
            } else {
                IUsePlayerAnimator* animator4 = mAnimator;
                if (!animator4->isAnimEnd()) goto L67;
            }
            mIsEnd = true;
            goto L67;
        }
        PlayerCollision* collision = mCollision;
        if (!collision->isOnGround()) goto L67;
        PlayerProperty* property2 = mProperty;
        f32 x13 = -property2->mUpVec.x;
        f32 x14 = -property2->mUpVec.y;
        downDir.z = -property2->mUpVec.z;
        downDir.x = x13;
        downDir.y = x14;
        landVelocity.setMul(downDir, 10.0f);
        property2->mVelocity = landVelocity;
        IUsePlayerHipDropLand* hipDropListener = mHipDropListener;
        hipDropListener->onHipDropLand();
        IUsePlayerAnimator* animator3 = mAnimator;
        new (((sead::SafeString*)actionName2)) sead::SafeString("HipDropLand");
        animator3->startAnim((*(sead::SafeString*)actionName2));
        mState = cPlayerActionHipDropState_Land;
        mStateFrame = 0;
        goto L67;
    }
    if ((s32)mStateFrame == 0) {
        mIsEnd = false;
        IUsePlayerAnimator* animator = mAnimator;
        new (((sead::SafeString*)actionName)) sead::SafeString("HipDropStart");
        animator->startAnim((*(sead::SafeString*)actionName));
        PlayerProperty* property = mProperty;
        property->mVelocity.x = 0.0f;
        property->mVelocity.y = 0.0f;
        property->mVelocity.z = 0.0f;
    }
    animator2 = mAnimator;
    if (!animator2->isAnimEnd()) goto L67;
L61:;
    startDrop();
L67:;
    mStateFrame = (s32)mStateFrame + 1;
}

void PlayerActionHipDrop::end()
{
    PlayerVerticalLimitSkipFlag* verticalLimitSkipFlag = mVerticalLimitSkipFlag;
    verticalLimitSkipFlag->off();
}

PlayerActionHipDrop::PlayerActionHipDrop(IUsePlayerAnimator* animator, PlayerProperty* property, PlayerCollision* collision, PlayerVerticalLimitSkipFlag* verticalLimitSkipFlag, PlayerInput* input)
{
    mAnimator = animator;
    mIsEnd = false;
    mProperty = property;
    mCollision = collision;
    void* p = operator new(4);
    if (p) field<s32>(p, 0x0) = (s32)data_003D0FA8;
    mHipDropListener = (IUsePlayerHipDropLand*)p;
    mState = (PlayerActionHipDropState)0;
    mVerticalLimitSkipFlag = verticalLimitSkipFlag;
    mStateFrame = 0;
    mInput = input;
}
