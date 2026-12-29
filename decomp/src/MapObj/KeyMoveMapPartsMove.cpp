#include "MapObj/KeyMoveMapPartsMove.hpp"

#include "Item/ItemAppearPopUpAbove.hpp"
#include "Library/KeyPose/KeyPoseMove.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/KeyMoveMapParts.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetFunction.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void KeyMoveMapParts::exeMove()
{
    if (al::isFirstStep(this)) {
        if (mIsUseReaction) {
            al::startHitReaction(this, "\210\332\223\256\212\112\216\156" /* 移動開始 */);
            al::tryStartActionIfExist(this, "MoveLoop");
        }
        s32 keyMoveTime = toInt(al::calcKeyMoveMoveTime(mKeyPoseKeeper));
        if (keyMoveTime > 0) mMoveTime = keyMoveTime;
        f32 keyMoveSpeed = al::calcKeyMoveSpeed(mKeyPoseKeeper);
        if (keyMoveSpeed > 0.0f) mMoveSpeed = keyMoveSpeed;
        s32 moveTime = mMoveTime;
        if (moveTime > 0) {
            mMoveStep = moveTime;
        } else if (0.0f < mMoveSpeed) {
            f32 distance = al::calcKeyMoveDistance(mKeyPoseKeeper);
            s32 moveStep = toInt(distance / mMoveSpeed);
            mMoveStep = moveStep;
            if (moveStep <= 0) mMoveStep = 1;
        }
    }
    f32 rate = al::calcNerveRate(this, mMoveStep);
    sead::Vector3f* trans = al::getTransPtr(this);
    al::calcLerpKeyTrans(trans, mKeyPoseKeeper, rate);
    sead::Quatf* quat = al::getQuatPtr(this);
    al::calcSlerpKeyQuat(quat, mKeyPoseKeeper, rate);
    if (!al::isGreaterEqualStep(this, mMoveStep)) return;
    if (mIsUseReaction) al::startHitReaction(this, "\210\332\223\256\217\111\227\271" /* 移動終了 */);
    mKeyPoseKeeper->next();
    if (!mKeyPoseKeeper->mIsStop) {
        al::startNerveAction(this, "Wait");
        return;
    }
    if (!al::isExistAction(this, "StopSign")) {
        al::startNerveAction(this, "Stop");
        return;
    }
    al::startNerveAction(this, "StopSign");
}
