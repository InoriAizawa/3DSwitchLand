#include "Enemy/EnemyStateAirDiePressDown.hpp"

#include "Boss/BunbunStateBattle.hpp"
#include "Enemy/EnemyStateAirDamageParam.hpp"
#include "Enemy/EnemyStateAirDie.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorFaceToTarget.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/EnemyStateAirDamageNrvStart.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "MapObj/NoteObj.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void EnemyStateAirDiePressDown::appear()
{
    mIsDead = false;
    al::setVelocityZero(mActor);
    if (isTrampled()) al::addVelocityToGravity(mActor, *mParam->mTrampleStrength);
    const char* startActionName = getStartActionName();
    al::tryStartAction(mActor, startActionName);
    al::setNerve((al::LiveActor*)this, &sEnemyStateAirDamageNrvStart);
    sead::Vector3f* vector3f = al::getSceneCameraPos();
    al::faceToTarget(mActor, *vector3f);
}

bool EnemyStateAirDiePressDown::isTrampled()
{
    return true;
}

bool EnemyStateAirDiePressDown::isDie()
{
    return true;
}

const char* EnemyStateAirDiePressDown::getFallActionName()
{
    return NULL;
}

const char* EnemyStateAirDiePressDown::getLandActionName()
{
    return "DiePressDownLand";
}

const char* EnemyStateAirDiePressDown::getStartActionName()
{
    return "AirDiePressDown";
}
