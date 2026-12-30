#include "Item/ItemAppear.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PatapataWingWarperNrvEnd.hpp"
#include "Library/Nerve/TrampolineNrvWait.hpp"
#include "MapObj/Trampoline.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerBindPuppet.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Player/PuppetControl.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

// Whoever pushed jump in the last 7 frames, or does a ground pound, is thrown 12 higher.
void Trampoline::exeReaction()
{
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    sead::Vector3f inputDir;
    sead::Vector3f upDir;
    sead::Vector3f horizontalVelocity;
    sead::Vector3f jumpVelocity;
    bool v = al::isFirstStep(this);
    if (v) {
        al::tryStartAction(this, mJumpInputTimer > 0 ? "ReactionHigh" : "Reaction");
        PlayerBindPuppet* playerPuppet = mPlayerPuppet;
        if (playerPuppet) {
            sead::Vector3f* vector3f = &rp::getPuppetInputDir(playerPuppet);
            f32 x13 = vector3f->x;
            f32 y = vector3f->y;
            inputDir.z = vector3f->z;
            inputDir.x = x13;
            inputDir.y = y;
            bool v6 = al::normalizeOrZero(&inputDir);
            if (!v6) rp::setPuppetFront(mPlayerPuppet, inputDir);
            al::calcUpDirByQuat(&upDir, this);
            al::verticalizeVec(&horizontalVelocity, upDir, rp::getPuppetVelocity(mPlayerPuppet));
            f32 highJumpPower = 0.0f;
            horizontalVelocity.setMul(horizontalVelocity, !mIsKeepHorizontalSpeed ? highJumpPower : 1.0f);
            f32 jumpPower = (f32)mJumpPower;
            if (mJumpInputTimer > 0) highJumpPower = 12.0f;
            vector.setMul(upDir, highJumpPower + jumpPower);
            vector2 = vector;
            vector3.setAdd(horizontalVelocity, vector2);
            jumpVelocity = vector3;
            rp::setPuppetVelocity(mPlayerPuppet, jumpVelocity);
            rp::startPuppetAction(mPlayerPuppet, sead::SafeString(mJumpInputTimer > 0 ? "JumpTrampolineHigh" : "JumpTrampolineLow"));
            rp::endPuppetAndNull(&mPlayerPuppet, NULL);
        }
        mJumpInputTimer = 0;
        mFloorTouchTimer = 0;
    }
    bool v18 = al::isActionEnd(this);
    if (!v18) return;
    al::setNerve(this, &sTrampolineNrvWait);
}
