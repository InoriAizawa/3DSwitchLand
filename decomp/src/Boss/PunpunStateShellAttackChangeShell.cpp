#include "Boss/PunpunStateShellAttackChangeShell.hpp"

#include "Boss/Punpun.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Boss/PunpunStateShellAttack.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Camera/CameraCreate.hpp"
#include "Library/Collision/VelocityRebound.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/PartsModel.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PunpunStateShellAttackNrvSpinSign.hpp"
#include "MapObj/LavaGeyser.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void PunpunStateShellAttack::exeChangeShell()
{
    sead::Vector3f sensorOffset;
    f32 z;
    if (al::isFirstStep((al::IUseNerve*)this)) al::tryStartAction(mPunpun, "ChangeShell");
    if (al::isActionEnd(mPunpun)) {
        al::PartsModel* shell = mShell;
        shell->appear();
        mColliderRadius = al::getColliderRadius(mPunpun);
        mColliderOffsetY = al::getColliderOffsetY(mPunpun);
        f32 x17 = al::getSensorRadius(mShell, "Body");
        al::setColliderRadius(mPunpun, x17);
        f32 shellOffsetY = al::getSensorRadius(mShell, "Body");
        al::setColliderOffsetY(mPunpun, shellOffsetY);
        mSensorRadius = al::getSensorRadius(mPunpun, "Body");
        sead::Vector3f* vector3f = &al::getSensorFollowPosOffset(mPunpun, "Body");
        f32 x19 = vector3f->x;
        f32 y = vector3f->y;
        mSensorOffset.z = vector3f->z;
        mSensorOffset.x = x19;
        mSensorOffset.y = y;
        f32 x20 = al::getSensorRadius(mShell, "Body");
        al::setSensorRadius(mPunpun, "Body", x20 * 1.2f);
        f32 x21 = mSensorOffset.x;
        f32 x22 = al::getSensorRadius(mShell, "Body") * 1.2f;
        z = mSensorOffset.z;
        sensorOffset.x = x21;
        sensorOffset.y = x22;
        sensorOffset.z = z;
        al::setSensorFollowPosOffset(mPunpun, "Body", sensorOffset);
        al::setNerve((al::LiveActor*)this, &sPunpunStateShellAttackNrvSpinSign);
    }
}
