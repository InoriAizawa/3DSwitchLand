#include "Enemy/Wanwan.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/HitSensor/SensorMsg31.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WanwanNrvReturn.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetControl.hpp"
#include "Types.hpp"

void Wanwan::exeHitReaction()
{
    sead::Vector3f newTrans;
    sead::Vector3f horizontalOffset;
    sead::Vector3f rootOffset;
    sead::Vector3f vector;
    f32 y;
    f32 z;
    if (al::isFirstStep(this)) al::tryStartAction(this, "Wait");
    mMoveVelocity.y -= 4.0f;
    mMoveVelocity.setMul(mMoveVelocity, 0.98f);
    sead::Vector3f* vector3f = al::getTransPtr(this);
    vector3f->setAdd(*vector3f, mMoveVelocity);
    sead::Vector3f* vector3f2 = &al::getTrans(this);
    if (vector3f2->y < mRootTrans.y + 65.0f) {
        al::getTransPtr(this)->y = mRootTrans.y + 65.0f;
        y = mMoveVelocity.y;
        if (y < 0.0f) {
            f32 x16 = mMoveVelocity.z * 0.6f;
            mMoveVelocity.x *= 0.6f;
            mMoveVelocity.z = x16;
            if (y > -15.0f) {
                mMoveVelocity.y = 0.0f;
            } else {
                al::startHitReaction(this, "\226\337\202\350\222\206\222\205\222\156" /* 戻り中着地 */);
                mMoveVelocity.y *= -0.8f;
            }
        }
    }
    rootOffset.setSub(al::getTrans(this), mRootTrans);
    f32 x25 = rootOffset.x;
    z = rootOffset.z;
    horizontalOffset.x = x25;
    horizontalOffset.z = z;
    horizontalOffset.y = 0.0f;
    f32 rootDistance = __builtin_sqrtf(x25 * x25 + 0.0f * 0.0f + z * z);
    if (rootDistance >= 400.0f) {
        horizontalOffset.setMul(horizontalOffset, 1.0f / rootDistance);
        vector.setMul(horizontalOffset, 400.0f);
        newTrans = vector;
        newTrans.setAdd(newTrans, mRootTrans);
        sead::Vector3f* vector3f3 = &al::getTrans(this);
        newTrans.y = vector3f3->y;
        *al::getTransPtr(this) = newTrans;
        al::verticalizeVec(&mMoveVelocity, horizontalOffset, mMoveVelocity);
    }
    al::turnVecFromTarget(this, &mFrontDir, mRootTrans, 7.0f);
    updateChain(false);
    if (al::isGreaterStep(this, 0x28)) al::setNerve(this, &sWanwanNrvReturn);
}
