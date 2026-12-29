#include "MapObj/PoleGoalExeJump.hpp"

#include "Enemy/BombHeiUpdateVelocity.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/RotateVec.hpp"
#include "Library/Math/TurnQuatDirectionH.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PoleGoalNrvPose.hpp"
#include "Library/Scene/Scene.hpp"
#include "MapObj/PoleGoal.hpp"
#include "MapObj/PoleGoalType.hpp"
#include "Math/Vector.hpp"
#include "Npc/Peach.hpp"
#include "Player/PlayerPuppet.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/PuppetFunction.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "System/PhotoDatabase.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void PoleGoal::exeJump()
{
    sead::Vector3f jumpTrans;
    sead::Vector3f landTrans;
    sead::Vector3f puppetBack;
    sead::Vector3f sideDir;
    if (al::isFirstStep(this)) {
        if (mType != cPoleGoalType_Super || (mIsGoalPoseLv3 && !rp::isCurrentCourseCleared())) {
            rp::startPuppetAction(mPlayerPuppet, sead::SafeString("GoalPoleJump"));
        } else {
            rp::startPuppetAction(mPlayerPuppet, sead::SafeString("GoalPoleJumpSuper"));
        }
        PoleGoalType type = mType;
        if (type == cPoleGoalType_Normal || type == cPoleGoalType_Super) {
            al::endCamera(mDemoCamera);
            al::startCameraWithReset(mJumpCamera);
        }
        if (mType == cPoleGoalType_Last) mPeach->startGoalPoseWait();
        sead::Vector3f* puppetFront = &rp::getPuppetFront(mPlayerPuppet);
        f32 backX = -puppetFront->x;
        f32 backY = -puppetFront->y;
        puppetBack.z = -puppetFront->z;
        puppetBack.x = backX;
        puppetBack.y = backY;
        rp::setPuppetFront(mPlayerPuppet, puppetBack);
        rp::calcPuppetQuat(&mPlayerQuat, mPlayerPuppet);
        sead::Vector3f* puppetTrans = &rp::getPuppetTrans(mPlayerPuppet);
        mJumpStartTrans.x = puppetTrans->x;
        mJumpStartTrans.y = puppetTrans->y;
        mJumpStartTrans.z = puppetTrans->z;
    }
    sead::Vector3f* trans = &al::getTrans(this);
    f32 transX = trans->x;
    f32 transY = trans->y;
    landTrans.z = trans->z;
    landTrans.x = transX;
    landTrans.y = transY;
    al::calcSideDir(&sideDir, this);
    al::turnQuatToDirectionH(&mPlayerQuat, sideDir, 5.0f);
    rp::setPuppetQuat(mPlayerPuppet, mPlayerQuat);
    if (mType == cPoleGoalType_Last) {
        landTrans.setMulAdd(450.0f, sideDir, landTrans);
    } else {
        landTrans.setMulAdd(350.0f, sideDir, landTrans);
    }
    al::lerpVec(&jumpTrans, mJumpStartTrans, landTrans, al::calcNerveRate(this, 0x1A));
    f32 jumpHeight = al::calcNerveUpDownValue(this, 0xC, 2, 0xC, 250.0f);
    jumpTrans.y = jumpHeight + jumpTrans.y;
    if (al::isStep(this, 0x19)) {
        PoleGoalType type2 = mType;
        if (type2 == cPoleGoalType_Normal) {
            rp::startPuppetAction(mPlayerPuppet, sead::SafeString("GoalPoleLand"));
        } else if (type2 == cPoleGoalType_Super) {
            if (mIsGoalPoseLv3 && !rp::isCurrentCourseCleared()) {
                rp::startPuppetAction(mPlayerPuppet, sead::SafeString("GoalPoleLandLv3"));
            } else {
                rp::startPuppetAction(mPlayerPuppet, sead::SafeString("GoalPoleLandSuper"));
            }
        } else if (type2 == cPoleGoalType_Last) {
            rp::startPuppetAction(mPlayerPuppet, sead::SafeString("GoalPoleLandLast"));
        }
    }
    rp::setPuppetTrans(mPlayerPuppet, jumpTrans);
    if (al::isGreaterEqualStep(this, 0x1A)) al::setNerve(this, &sPoleGoalNrvPose);
}
