#include "Item/CoinChargerStart.hpp"
#include "Library/LiveActor/ActorShowModel.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "MapObj/PropellerBlock.hpp"
#include "MapObj/PropellerBlockPropeller.hpp"
#include "Math/Vector.hpp"

// Taken off at the goal, it gives a 1-Up when it disappears.
void PropellerBlock::exeBlow()
{
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    if (al::isFirstStep(this)) {
        al::onCollide(this);
        al::showModelIfHide(this);
        al::showModelIfHide(mPropeller);
    }
    sead::Vector3f* vector3f = al::getVelocityPtr(this);
    vector2.x = 0.0f;
    vector2.y = -2.0f;
    vector2.z = 0.0f;
    vector3f->setAdd(*vector3f, vector2);
    sead::Vector3f* vector3f2 = &al::getVelocity(this);
    if (vector3f2->y < -50.0f) al::getVelocityPtr(this)->y = -50.0f;
    if (al::isCollidedCeilingVelocity(this)) al::getVelocityPtr(this)->y = 0.0f;
    if (al::isCollidedWallVelocity(this)) {
        al::getVelocityPtr(this)->x = 0.0f;
        al::getVelocityPtr(this)->z = 0.0f;
    }
    if (al::isCollidedGround(this)) {
        sead::Vector3f* vector3f3 = &al::getVelocity(this);
        if (0.0f > vector3f3->y) {
            sead::Vector3f* vector3f4 = al::getVelocityPtr(this);
            vector3f4->x = 0.0f;
            vector3f4->y = 0.0f;
            vector3f4->z = 0.0f;
        }
    }
    if (al::isGreaterEqualStep(this, 0x14)) {
        al::startHitReaction(this, "\217\301\226\305" /* 消滅 */);
        if (mIsRemovedAtGoal) {
            sead::Vector3f* vector3f5 = &al::getTrans(this);
            vector.setMul(sead::Vector3f::ey, 100.0f);
            vector3 = vector;
            vector4.setAdd(*vector3f5, vector3);
            rp::getOneUp(vector4.x, vector4.y, vector4.z);
        }
        kill();
    }
}
