#include "Library/Nerve/PoleGoalNrvPose.hpp"

#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PoleGoalNrvPoseWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Stage/StageSwitchTryOn.hpp"
#include "MapObj/PoleGoal.hpp"
#include "MapObj/PoleGoalType.hpp"
#include "MapObj/WoodBoxTrace.hpp"
#include "Math/Vector.hpp"
#include "Npc/Peach.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "System/PhotoDatabase.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void Peach::startGoalPoseLast(bool isPlayerMini)
{
    sead::Quatf* quat = &al::getQuat(this);
    al::rotateQuatYDirDegree(al::getQuatPtr(this), *quat, -90.0f);
    if (!isPlayerMini) {
        al::tryStartAction(this, "GoalPoseLast");
        return;
    }
    al::tryStartAction(this, "GoalPoseLastMini");
}

void PoleGoalNrvPose::execute(al::NerveKeeper* a1)
{
    PoleGoal* host = (PoleGoal*)a1->mHost;
    if (!rp::isPuppetActionEnd(host->mPlayerPuppet)) return;
    sead::Quatf* quat = &al::getQuat(host);
    rp::setPuppetQuat(host->mPlayerPuppet, *quat);
    PoleGoalType type = host->mType;
    if (type == cPoleGoalType_Normal) {
        rp::startPuppetAction(host->mPlayerPuppet, sead::SafeString("GoalPose"));
    } else if (type == cPoleGoalType_Super) {
        if (host->mIsGoalPoseLv3 && !rp::isCurrentCourseCleared()) {
            rp::startPuppetAction(host->mPlayerPuppet, sead::SafeString("GoalPoseLv3"));
        } else {
            rp::startPuppetAction(host->mPlayerPuppet, sead::SafeString("GoalPoseSuper"));
        }
    } else if (type == cPoleGoalType_Last) {
        al::endCamera(host->mDemoCamera);
        al::startCameraWithReset(host->mJumpCamera);
        rp::startPuppetAction(host->mPlayerPuppet, sead::SafeString("GoalPoseLast"));
        s32 isMini = 0;
        if (rp::isPlayerFigureMini()) isMini = 1;
        host->mPeach->startGoalPoseLast(isMini);
    }
    al::setNerve(host, &sPoleGoalNrvPoseWait);
}
