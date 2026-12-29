#include "Npc/PeachNerves.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Joint/JointLookAtAppend.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorFaceToTarget.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/PeachNrvCaptivityWait.hpp"
#include "Library/Nerve/PeachNrvCaptivityWaitL.hpp"
#include "Library/Nerve/PeachNrvCaptivityWaitR.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"
#include "Npc/Peach.hpp"
#include "Npc/PeachParts.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Types.hpp"

void PeachNrvCaptivityWaitL::executeOnEnd(al::NerveKeeper* a1)
{
    ((Peach*)a1->mHost)->mJointLookAtController->mIsValid = false;
}

void PeachNrvCaptivityWaitL::execute(al::NerveKeeper* a1)
{
    sead::Vector3f toPlayerDir;
    sead::Vector3f lookAtPos;
    sead::Vector3f frontDir;
    sead::Vector3f toPlayer;
    Peach* host = (Peach*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "CaptivityWaitL");
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    lookAtPos.x = sead::Vector3f::zero.x;
    lookAtPos.y = y;
    lookAtPos.z = z;
    rp::getPlayerLookAtPos(&lookAtPos);
    host->mJointLookAtController->setTargetPos(lookAtPos);
    sead::Vector3f* playerPos = &rp::getPlayerTrans();
    toPlayer.setSub(*playerPos, al::getTrans(host));
    toPlayerDir = toPlayer;
    al::normalizeOrZero(&toPlayerDir);
    al::calcFrontDir(&frontDir, host);
    f32 frontDot = frontDir.x * toPlayerDir.x + frontDir.y * toPlayerDir.y + frontDir.z * toPlayerDir.z;
    if (frontDot > -0.6f && frontDot < 0.6f) {
        al::setNerve(host, &sPeachNrvCaptivityWait);
        return;
    }
    if (frontDot <= 0.6f) return;
    al::setNerve(host, &sPeachNrvCaptivityWaitR);
}

void PeachNrvCaptivityWait::executeOnEnd(al::NerveKeeper* a1)
{
    ((Peach*)a1->mHost)->mJointLookAtController->mIsValid = false;
}

void PeachNrvCaptivityWait::execute(al::NerveKeeper* a1)
{
    sead::Vector3f toPlayerDir;
    sead::Vector3f lookAtPos;
    sead::Vector3f frontDir;
    sead::Vector3f toPlayer;
    Peach* host = (Peach*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "CaptivityWait");
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    lookAtPos.x = sead::Vector3f::zero.x;
    lookAtPos.y = y;
    lookAtPos.z = z;
    rp::getPlayerLookAtPos(&lookAtPos);
    host->mJointLookAtController->setTargetPos(lookAtPos);
    sead::Vector3f* playerPos = &rp::getPlayerTrans();
    toPlayer.setSub(*playerPos, al::getTrans(host));
    toPlayerDir = toPlayer;
    al::normalizeOrZero(&toPlayerDir);
    al::calcFrontDir(&frontDir, host);
    f32 frontDot = frontDir.x * toPlayerDir.x + frontDir.y * toPlayerDir.y + frontDir.z * toPlayerDir.z;
    if (frontDot < -0.6f) {
        al::setNerve(host, &sPeachNrvCaptivityWaitL);
        return;
    }
    if (frontDot <= 0.6f) return;
    al::setNerve(host, &sPeachNrvCaptivityWaitR);
}

void PeachNrvCaptivityWaitR::executeOnEnd(al::NerveKeeper* a1)
{
    ((Peach*)a1->mHost)->mJointLookAtController->mIsValid = false;
}

void PeachNrvCaptivityWaitR::execute(al::NerveKeeper* a1)
{
    sead::Vector3f toPlayerDir;
    sead::Vector3f lookAtPos;
    sead::Vector3f frontDir;
    sead::Vector3f toPlayer;
    Peach* host = (Peach*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "CaptivityWaitR");
    lookAtPos = *&sead::Vector3f::zero;
    rp::getPlayerLookAtPos(&lookAtPos);
    host->mJointLookAtController->setTargetPos(lookAtPos);
    sead::Vector3f* playerPos = &rp::getPlayerTrans();
    toPlayer.setSub(*playerPos, al::getTrans(host));
    toPlayerDir = toPlayer;
    al::normalizeOrZero(&toPlayerDir);
    al::calcFrontDir(&frontDir, host);
    f32 frontDot = frontDir.x * toPlayerDir.x + frontDir.y * toPlayerDir.y + frontDir.z * toPlayerDir.z;
    if (frontDot < -0.6f) {
        al::setNerve(host, &sPeachNrvCaptivityWaitL);
        return;
    }
    if (frontDot <= -0.6f || frontDot >= 0.6f) return;
    al::setNerve(host, &sPeachNrvCaptivityWait);
}
