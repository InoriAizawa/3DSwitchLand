#include "Boss/KoopaMovePointSearch.hpp"
#include "Enemy/Gesso.hpp"
#include "Enemy/GessoParts.hpp"
#include "Enemy/RailPointList.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Collision/CollidedCeiling.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/RotateVec.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Nerve/GessoNrvAttackEnd.hpp"
#include "Library/Nerve/GessoNrvAttackHitCeiling.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "System/StaticInitializersPoo.hpp"
#include "Types.hpp"

void Gesso::exeAttack()
{
    sead::Vector3f vector2;
    sead::Vector3f playerDir;
    sead::Vector3f vector;
    sead::Vector3f velocity;
    if (al::isFirstStep(this)) {
        al::onDrawClipping(this);
        al::tryStartAction(this, "Attack");
        sead::Vector3f* playerTrans = &rp::getPlayerPos();
        vector.setSub(*playerTrans, al::getTrans(this));
        playerDir = vector;
        al::normalize(&playerDir);
        al::rotateVecToVec(&playerDir, &sead::Vector3f::ey, &playerDir, 0.0f);
        vector2.setMul(playerDir, 40.0f);
        f32 y = vector2.y;
        f32 z = vector2.z;
        velocity.x = vector2.x;
        velocity.y = y;
        velocity.z = z;
        al::addVelocity(this, velocity);
    }
    updateVelocity();
    sead::Vector3f* trans = &al::getTrans(this);
    al::AreaObj* areaObj = al::tryFindAreaObj(mAreaObjGroup, *trans);
    if (areaObj) mAreaObj = areaObj;
    if (!al::keepInArea(&mAreaNearestPos, this, mAreaObjGroup, mAreaObj)) {
        if (al::isCollidedCeiling(this)) {
            al::setNerve(this, &sGessoNrvAttackHitCeiling);
            return;
        }
        if (!al::isGreaterStep(this, 0xF)) return;
    }
    al::setNerve(this, &sGessoNrvAttackEnd);
}
