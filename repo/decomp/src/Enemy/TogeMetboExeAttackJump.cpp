#include "Enemy/TogeMetbo.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/TogeMetboNrvAttackFall.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void TogeMetbo::exeAttackJump()
{
    sead::Vector3f jumpVelocity;
    sead::Vector3f frontVelocity;
    sead::Vector3f upVelocity;
    sead::Vector3f frontWork;
    if (al::isFirstStep(this)) {
        al::tryStartAction(this, "AttackJump");
        sead::Vector3f* velocity = al::getVelocityPtr(this);
        frontWork.setMul(al::getFront(this), 8.0f);
        frontVelocity = frontWork;
        upVelocity.x = 0.0f;
        upVelocity.y = 55.0f;
        upVelocity.z = 0.0f;
        jumpVelocity.setAdd(frontVelocity, upVelocity);
        *velocity = jumpVelocity;
    }
    sead::Vector3f* velocityXZ = al::getVelocityPtr(this);
    velocityXZ->x *= 0.98f;
    f32* velocityY = &al::getVelocityPtr(this)->y;
    *velocityY -= 5.0f;
    f32* velocityZ = &al::getVelocityPtr(this)->z;
    *velocityZ *= 0.98f;
    if (!al::isActionEnd(this)) return;
    al::setNerve(this, &sTogeMetboNrvAttackFall);
}
