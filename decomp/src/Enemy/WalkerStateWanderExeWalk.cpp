#include "Enemy/WalkerStateWanderExeWalk.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/WalkerStateWander.hpp"
#include "Enemy/WalkerStateWanderParts.hpp"
#include "Enemy/WalkerVelocity.hpp"
#include "Enemy/WalkerWanderAreaTarget.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/CourseList.hpp"
#include "Layout/CourseSelectBGExeWait.hpp"
#include "Layout/PaneMiiPicture.hpp"
#include "Layout/PaneWorldCourseText.hpp"
#include "Layout/WipeCurtain.hpp"
#include "Library/Crt/MathF.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorSight.hpp"
#include "Library/LiveActor/ActorTurnVec.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Message/MessageSystemLayoutMessage.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nerve/WipeCurtainNrvCloseResult.hpp"
#include "Library/Util/IsFallNextMove.hpp"
#include "MapObj/PropellerBlock.hpp"
#include "Math/Vector.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Scene/PhotoAlbumScene.hpp"
#include "Sequence/ProductStageStartParam.hpp"
#include "System/StaticInitializersCounterMii.hpp"
#include "Types.hpp"

void WalkerStateWander::exeWalk()
{
    if (al::isFirstStep((al::IUseNerve*)this) && !al::isSklAnimPlaying(mActor, mWanderParam->mWalkActionName.cstr(), 0)) {
        const char* actionName = mWanderParam->mWalkActionName.cstr();
        al::tryStartAction(mActor, actionName);
    }
    al::turnVecToTarget(mActor, mFront, mWanderArea->mTarget, mWanderParam->mTurnSpeedDegree);
    if (al::isFaceToTargetDegreeH(mActor, mWanderArea->mTarget, *mFront, 8.0f)) {
        sead::Vector3f* velocity = al::getVelocityPtr(mActor);
        velocity->setMulAdd(mWanderParam->mWalkAccel, *mFront, *velocity);
    }
    rp::updateWalkerVelocity(mActor, mParam);
    if (!al::isFallNextMove(mActor, 150.0f, 150.0f, mParam->mFallCheckDistance)) {
        if (!al::isGreaterStep((al::IUseNerve*)this, mWanderParam->mWalkTime) && !mWanderArea->isNearTarget(mActor, mWanderParam->mNearTargetDistance)) return;
    } else {
        al::setVelocityZero(mActor);
    }
    al::setNerve((al::LiveActor*)this, &sWalkerStateWanderNrvWait);
}

void WipeCurtain::setBestTime(s32 time)
{
    mTime = time;
    if (time == 0 || !rp::isGetAnyStar()) {
        al::hidePane(this, "BestTime");
        return;
    }
    al::showPane(this, "BestTime");
    rp::setPaneSystemMessage(this, "TxtTime", al::getLayoutMessage("WipeCurtain"), "WipeCurtain_BestTime");
    rp::setPaneCounterTime(this, "TxtTimeCounter", time);
}

void WipeCurtain::appearResult()
{
    al::LayoutActor::appear();
    al::setNerve((al::LiveActor*)this, &sWipeCurtainNrvCloseResult);
}

void WipeCurtain::setClearTime(s32 time, bool isNew)
{
    mTime = time;
    mIsClearTimeNew = isNew;
    if (time == 0 || !rp::isGetAnyStar()) {
        al::hidePane(this, "BestTime");
        return;
    }
    al::showPane(this, "BestTime");
    rp::setPaneSystemMessage(this, "TxtTime", al::getLayoutMessage("WipeCurtain"), "WipeCurtain_ClearTime");
    rp::setPaneCounterTime(this, "TxtTimeCounter", time);
}

void WipeCurtain::setWorldText(ProductStageStartParam* startParam)
{
    s32 b10[2];
    CourseId::fromStartParam((CourseId*)b10, startParam);
    rp::setPaneWorldCourseText(this, "TxtWorld", *(CourseId*)b10);
}
