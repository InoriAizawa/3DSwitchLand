#include "Library/Nerve/KeyMoveAndFallPartsNrvFall.hpp"

#include "Library/Collision/TriangleCode.hpp"
#include "Library/KeyPose/KeyPoseCurrentTrans.hpp"
#include "Library/LiveActor/ActorAddRotateY.hpp"
#include "Library/LiveActor/ActorSight.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Placement/PlacementArg6.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Rail/BezierRailPartLength.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/KeyMoveAndFallParts.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void KeyMoveAndFallPartsNrvFall::execute(al::NerveKeeper* a1)
{
    sead::Vector3f fallVelocity;
    f32 y;
    KeyMoveAndFallParts* host = (KeyMoveAndFallParts*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryGetArg6(&host->mFallAccel, *al::getNextKeyPlacementInfo(host->mKeyPoseKeeper));
        host->mFallAccel *= 0.01f;
        sead::Vector3f* currentKeyTrans = &al::getCurrentKeyTrans(host->mKeyPoseKeeper);
        y = currentKeyTrans->y;
        sead::Vector3f* nextKeyTrans = &al::getNextKeyTrans(host->mKeyPoseKeeper);
        host->mFallStep = toInt(__builtin_sqrtf((y - nextKeyTrans->y) * 2.0f / host->mFallAccel));
    }
    f32 fallAccel = -host->mFallAccel;
    fallVelocity.x = 0.0f;
    fallVelocity.y = fallAccel;
    fallVelocity.z = 0.0f;
    al::addVelocity(host, fallVelocity);
    if (al::isGreaterEqualStep(host, host->mFallStep - 1)) {
        al::setTrans(host, al::getNextKeyTrans(host->mKeyPoseKeeper));
        al::setVelocityZero(host);
        if (!host->mIsDisappearAtEnd) {
            al::startNerveAction(host, "Stop");
            return;
        }
        al::startNerveAction(host, "Disappear");
    }
}

bool al::tryGetArg6(f32* arg, const al::ByamlIter& iter)
{
    return al::tryGetArgF32(arg, iter, "Arg6");
}

const char* KeyMoveAndFallPartsNrvFall::getActionName()
{
    return "Fall";
}
