#include "Boss/KoopaFunction.hpp"
#include "Enemy/Choropu.hpp"
#include "Enemy/RailPointList.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorVelocityScale.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/ChoropuNrvWalk.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "MapObj/NoteObj.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetControl.hpp"
#include "Types.hpp"

void Choropu::exeTurn()
{
    sead::Vector3f toPoint;
    sead::Vector3f toPointWork;
    if (al::isFirstStep(this)) {
        al::setVelocityZero(this);
        al::tryStartAction(this, "Turn");
    }
    sead::Vector3f* railPoint = mRailPoints->getCurrentPoint();
    toPointWork.setSub(*railPoint, al::getTrans(this));
    toPoint = toPointWork;
    al::verticalizeVec(&toPoint, al::getGravity(this), toPoint);
    f32 toPointX = toPoint.x;
    f32 y = toPoint.y;
    f32 toPointZ = toPoint.z;
    if (__builtin_sqrtf(toPointX * toPointX + y * y + toPointZ * toPointZ) >= 10.0f) {
        sead::Vector3f* front = &al::getFront(this);
        f32 frontDot = toPoint.x * front->x + toPoint.y * front->y + toPoint.z * front->z;
        if (!(frontDot > cosF(0.2617994f))) {
            rp::turnToTargetDegree(this, *mRailPoints->getCurrentPoint(), 10.0f);
            if (!al::isOnGround(this, 0)) {
                al::addVelocityToGravity(this, 2.8f);
                al::scaleVelocity(this, 0.98f);
                return;
            }
            al::addVelocityToGravity(this, 0.5f);
            al::scaleVelocity(this, 0.86f);
            return;
        }
    }
    al::setNerve(this, &sChoropuNrvWalk);
}
