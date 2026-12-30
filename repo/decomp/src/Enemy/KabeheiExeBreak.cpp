#include "Enemy/Kabehei.hpp"
#include "Enemy/KabeheiMove.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorResetPosition.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void Kabehei::exeBreak()
{
    sead::Vector3f coinTransWork;
    sead::Vector3f coinOffsetWork;
    sead::Vector3f coinOffset;
    sead::Vector3f coinTrans;
    sead::Vector3f transWork;
    sead::Vector3f offset;
    sead::Vector3f appearTrans;
    sead::Vector3f offsetWork;
    const char* appearAction;
    if (al::isFirstStep(this)) {
        al::LiveActor* breakTraceModel = al::getSubActor(this, "\220\325\203\202\203\146\203\213" /* 跡モデル */);
        if (al::isHalfProbability()) {
            appearAction = "AppearA";
        } else {
            appearAction = "AppearB";
        }
        al::tryStartAction(breakTraceModel, appearAction);
        offsetWork.setMul(mSideDir, mMoveOffset);
        offset = offsetWork;
        transWork.setAdd(mInitTrans, offset);
        appearTrans = transWork;
        al::resetPosition(breakTraceModel, appearTrans);
        al::startHitReactionBreak(this);
        breakTraceModel->appear();
        sead::Vector3f* trans = &al::getTrans(this);
        coinOffsetWork.setMul(sead::Vector3f::ey, 200.0f);
        f32 y = coinOffsetWork.y;
        f32 z = coinOffsetWork.z;
        coinOffset.x = coinOffsetWork.x;
        coinOffset.y = y;
        coinOffset.z = z;
        coinTransWork.setAdd(*trans, coinOffset);
        f32 y2 = coinTransWork.y;
        f32 z2 = coinTransWork.z;
        coinTrans.x = coinTransWork.x;
        coinTrans.y = y2;
        coinTrans.z = z2;
        rp::appearCountUpCoinThreeThunk(this, coinTrans);
    }
    if (!al::isGreaterEqualStep(this, 1)) return;
    kill();
}
