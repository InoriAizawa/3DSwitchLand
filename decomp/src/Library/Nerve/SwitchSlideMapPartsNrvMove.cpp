#include "Library/Nerve/SwitchSlideMapPartsNrvMove.hpp"

#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/SwitchSlideMapParts.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

const char* SwitchSlideMapPartsNrvMove::getActionName()
{
    return "Move";
}

void SwitchSlideMapPartsNrvMove::execute(al::NerveKeeper* nerveKeeper)
{
    SwitchSlideMapParts* host = (SwitchSlideMapParts*)nerveKeeper->mHost;
    bool isFirstStep = al::isFirstStep(host);
    if (isFirstStep) host->mMoveSpeed = host->mMoveDistance / (f32)(host->mIsSwitchOn ? host->mMoveTimeOn : host->mMoveTimeOff);
    s32 isMoveEnd = 0;
    if (!host->mIsSwitchOn) {
        f32 offsetBack = host->mMoveOffset - host->mMoveSpeed;
        host->mMoveOffset = offsetBack;
        if (offsetBack < 0.0f) {
            isMoveEnd = 1;
            host->mMoveOffset = 0.0f;
        }
    } else {
        f32 moveDistance = host->mMoveDistance;
        f32 offsetForward = host->mMoveOffset + host->mMoveSpeed;
        host->mMoveOffset = offsetForward;
        if (offsetForward > moveDistance) {
            host->mMoveOffset = moveDistance;
            isMoveEnd = 1;
        }
    }
    sead::Quatf* quat = &al::getQuat(host);
    al::setTransOffsetLocalDir(host, *quat, host->mStartTrans, host->mMoveAxis, host->mMoveOffset);
    if (isMoveEnd == 0) return;
    al::startNerveAction(host, "StopSign");
}
