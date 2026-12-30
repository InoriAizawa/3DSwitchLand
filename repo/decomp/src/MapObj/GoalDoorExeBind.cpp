#include "MapObj/GoalDoorExeBind.hpp"

#include "Item/CoinChargerStart.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorMultVecPose.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/GoalDoorNrvIn.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveJumpRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PatapataWingWarperNrvEnd.hpp"
#include "MapObj/GoalDoor.hpp"
#include "MapObj/WoodBoxTrace.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppet.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/PuppetFunction.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "System/SafeString.hpp"

void GoalDoor::exeBind()
{
    sead::Quatf bindQuat;
    sead::Quatf doorQuat;
    sead::Vector3f frontOffset;
    sead::Vector3f bindTrans;
    if (al::isFirstStep(this)) {
        rp::setPuppetVelocity(mPuppet, sead::Vector3f::zero);
        sead::Vector3f* puppetTrans = &rp::getPuppetTrans(mPuppet);
        mPuppetTrans.x = puppetTrans->x;
        mPuppetTrans.y = puppetTrans->y;
        mPuppetTrans.z = puppetTrans->z;
        rp::hidePuppetSilhouette(mPuppet);
        rp::startPuppetAction(mPuppet, sead::SafeString("Wait"));
        rp::calcPuppetQuat(&mPuppetQuat, mPuppet);
        frontOffset.x = 0.0f;
        frontOffset.y = 0.0f;
        frontOffset.z = 75.0f;
        al::multVecPose(&mDoorFrontTrans, this, frontOffset);
        mIsCaught = true;
    }
    al::lerpVec(&bindTrans, mPuppetTrans, mDoorFrontTrans, al::calcNerveJumpRate(this, 6));
    rp::setPuppetTrans(mPuppet, bindTrans);
    al::rotateQuatYDirDegree(&doorQuat, al::getQuat(this), 180.0f);
    al::slerpQuat(&bindQuat, mPuppetQuat, doorQuat, al::calcNerveJumpRate(this, 6));
    rp::setPuppetQuat(mPuppet, bindQuat);
    if (al::isGreaterStep(this, 6)) al::setNerve(this, &sGoalDoorNrvIn);
}
