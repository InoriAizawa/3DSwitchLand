#include "Item/CoinChargerStart.hpp"
#include "Library/LiveActor/ActorShowModel.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "MapObj/CoinBox.hpp"
#include "Math/Vector.hpp"

// One that is taken off at the goal pole gives a 1-Up.
void CoinBox::exeBlow()
{
    sead::Vector3f oneUpPos;
    sead::Vector3f oneUpOffset;
    sead::Vector3f gravityAccel;
    sead::Vector3f oneUpOffsetWork;
    if (al::isFirstStep(this)) {
        al::onCollide(this);
        al::showModelIfHide(this);
    }
    sead::Vector3f* velocity = al::getVelocityPtr(this);
    gravityAccel.x = 0.0f;
    gravityAccel.y = -2.0f;
    gravityAccel.z = 0.0f;
    velocity->setAdd(*velocity, gravityAccel);
    sead::Vector3f* curVelocity = &al::getVelocity(this);
    if (curVelocity->y < -50.0f) al::getVelocityPtr(this)->y = -50.0f;
    if (al::isCollidedCeilingVelocity(this)) al::getVelocityPtr(this)->y = 0.0f;
    if (al::isCollidedWallVelocity(this)) {
        al::getVelocityPtr(this)->x = 0.0f;
        al::getVelocityPtr(this)->z = 0.0f;
    }
    if (al::isCollidedGround(this)) {
        sead::Vector3f* groundVelocity = &al::getVelocity(this);
        if (0.0f > groundVelocity->y) {
            sead::Vector3f* stopVelocity = al::getVelocityPtr(this);
            stopVelocity->x = 0.0f;
            stopVelocity->y = 0.0f;
            stopVelocity->z = 0.0f;
        }
    }
    if (al::isGreaterEqualStep(this, 0x14)) {
        al::startHitReaction(this, "\217\301\226\305" /* 消滅 */);
        if (mIsRemovedAtGoal) {
            sead::Vector3f* trans = &al::getTrans(this);
            oneUpOffsetWork.setMul(sead::Vector3f::ey, 100.0f);
            oneUpOffset = oneUpOffsetWork;
            oneUpPos.setAdd(*trans, oneUpOffset);
            rp::getOneUp(oneUpPos.x, oneUpPos.y, oneUpPos.z);
        }
        kill();
    }
}
