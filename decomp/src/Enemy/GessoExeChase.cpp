#include "Boss/KoopaMovePointSearch.hpp"
#include "Enemy/Gesso.hpp"
#include "Enemy/GessoParts.hpp"
#include "Enemy/RailPointList.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/StaffRollLayoutHolder.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorSensingArea.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/RotateVec.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Nerve/GessoNrvAttackEnd.hpp"
#include "Library/Nerve/GessoNrvAttackSign.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "MapObj/PropellerBlock.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Raw.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "System/StaticInitializersPoo.hpp"
#include "Types.hpp"

void Gesso::exeChase()
{
    sead::Vector3f up;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    sead::Vector3f targetDir;
    sead::Vector3f velocity;
    sead::Vector3f targetPos;
    f32 y;
    if (al::isFirstStep(this) && !al::isSklAnimPlaying(this, "Chase", 0)) al::tryStartAction(this, "Chase");
    updateVelocity();
    s32 step = al::getNerveStep(this);
    s32 v9 = (s32)((join(0, step) + (s64)(s32)(s32)0x88888889 * step) >> 32);
    s32 v10 = (v9 >> 4) - (v9 >> 0x1F);
    if (step + (v10 - (v10 << 4) << 1) == 2) {
        sead::Vector3f* playerTrans = &rp::getPlayerPos();
        f32 x21 = playerTrans->x;
        y = playerTrans->y;
        targetPos.z = playerTrans->z;
        targetPos.x = x21;
        targetPos.y = y;
        targetPos.y = y + -220.0f;
        vector.setSub(targetPos, al::getTrans(this));
        targetDir = vector;
        al::normalize(&targetDir);
        al::rotateVecToVec(&targetDir, &sead::Vector3f::ey, &targetDir, 30.0f);
        vector2.setMul(targetDir, 30.0f);
        velocity = vector2;
        al::addVelocity(this, velocity);
    }
    sead::Vector3f* trans = &al::getTrans(this);
    al::AreaObj* areaObj = al::tryFindAreaObj(mAreaObjGroup, *trans);
    if (areaObj) mAreaObj = areaObj;
    if (rp::isPlayerInvincible() || (al::keepInArea(&mAreaNearestPos, this, mAreaObjGroup, mAreaObj) && !al::isInAreaObj(mAreaObjGroup, rp::getPlayerPos()))) {
        al::setNerve(this, &sGessoNrvAttackEnd);
        return;
    }
    if (al::isGreaterStep(this, 0x28)) {
        sead::Vector3f* attackTrans = &al::getTrans(this);
        f32 y2 = attackTrans->y;
        sead::Vector3f* attackPlayerTrans = &rp::getPlayerPos();
        if (y2 < attackPlayerTrans->y + -150.0f) {
            sead::Vector3f* gravity = &al::getGravity(this);
            f32 x69 = -gravity->x;
            f32 x70 = -gravity->y;
            up.z = -gravity->z;
            up.x = x69;
            up.y = x70;
            if (al::isNearTargetInAngle(this, rp::getPlayerPos(), up, 500.0f, 40.0f)) {
                al::setNerve(this, &sGessoNrvAttackSign);
                return;
            }
        }
        if (al::isGreaterStep(this, 0x5A) || !isPlayerInAttackRange()) al::setNerve(this, &sGessoNrvAttackSign);
    }
}
