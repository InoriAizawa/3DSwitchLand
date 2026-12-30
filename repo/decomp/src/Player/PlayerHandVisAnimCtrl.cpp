#include "Player/PlayerHandVisAnimCtrl.hpp"

#include "Library/Collision/VelocityRebound.hpp"
#include "Player/PlayerArchiveNamesGet.hpp"
#include "Player/PlayerDecoration.hpp"
#include "Player/PlayerHandControlJoint.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void PlayerHandVisAnimCtrl::init()
{
    al::startVisAnim(mHand, mAnimName);
    al::setVisAnimFrame(mHand, 0.0f);
    al::setVisAnimFrameRate(mHand, 0.0f);
}

void PlayerHandVisAnimCtrl::update()
{
    PlayerHandControlJoint* controlJoint = mControlJoint;
    controlJoint->getFrame();
    PlayerHandControlJoint* controlJoint2 = mControlJoint;
    f32 frame9 = controlJoint2->getFrame();
    al::setVisAnimFrame(mHand, (f32)(u32)toUInt((frame9 - mFrameOffset + 0.5f) * 0.1f));
}

PlayerHandVisAnimCtrl::PlayerHandVisAnimCtrl(PlayerDecoration* hand, const char* animName, PlayerHandControlJoint* controlJoint, f32 frameOffset)
{
    mHand = hand;
    mAnimName = animName;
    mControlJoint = controlJoint;
    mFrameOffset = frameOffset;
}
