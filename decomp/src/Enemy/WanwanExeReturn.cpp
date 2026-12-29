#include "Enemy/Wanwan.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Camera/SceneCameraUpDir.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorTurnVec.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WanwanNrvWait.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void Wanwan::exeReturn()
{
    sead::Vector3f pullWork;
    sead::Vector3f pullAccel;
    sead::Vector3f pullDir;
    sead::Vector3f toRoot;
    if (al::isFirstStep(this)) al::tryStartAction(this, "Wait");
    toRoot.setSub(mRootTrans, al::getTrans(this));
    f32 toRootZ = toRoot.z;
    pullDir.x = toRoot.x;
    pullDir.z = toRootZ;
    pullDir.y = 0.0f;
    al::normalizeOrZero(&pullDir);
    pullWork.setMul(pullDir, 1.0f);
    pullAccel = pullWork;
    mMoveVelocity.setAdd(mMoveVelocity, pullAccel);
    mMoveVelocity.y -= 6.0f;
    mMoveVelocity.setMul(mMoveVelocity, 0.9f);
    sead::Vector3f* trans = al::getTransPtr(this);
    trans->setAdd(*trans, mMoveVelocity);
    sead::Vector3f* curTrans = &al::getTrans(this);
    if (curTrans->y < mRootTrans.y + 65.0f) {
        al::getTransPtr(this)->y = mRootTrans.y + 65.0f;
        mMoveVelocity.y = 0.0f;
        al::startHitReaction(this, "\226\337\202\350\222\206\222\205\222\156" /* 戻り中着地 */);
        mMoveVelocity.y += 20.0f;
    }
    f32 rootDistance = al::calcDistanceH(this, mRootTrans);
    if (rootDistance < 300.0f) al::turnVecToTarget(this, &mFrontDir, mRootTrans, 7.0f);
    updateChain(false);
    if (rootDistance < 30.0f) {
        f32 halfVelocityY = mMoveVelocity.y * 0.5f;
        mMoveVelocity.x *= 0.5f;
        mMoveVelocity.y = halfVelocityY;
        al::setNerve(this, &sWanwanNrvWait);
    }
}
