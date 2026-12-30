#include "Enemy/EnemyStateBlowDownParts.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/EnemyStateBlowDown.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorVelocityScale.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/EnemyStateBlowDownNrvBlowDown.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/NoteObj.hpp"
#include "Math/Vector.hpp"
#include "Save/GameDataFileReset.hpp"
#include "Types.hpp"

void EnemyStateBlowDown::appear()
{
    al::LiveActor* actor = mActor;
    sead::Vector3f* vector3f = al::getVelocityPtr(actor);
    f32* p = &mParam->mVelocityH;
    al::calcVelocityBlowDir(vector3f, actor, mBlowDir, *p, p[1]);
    al::setNerve((al::LiveActor*)this, &sEnemyStateBlowDownNrvBlowDown);
    mIsDead = false;
}

EnemyStateBlowDown::EnemyStateBlowDown(al::LiveActor* actor, EnemyStateBlowDownParam* param, const char* actionName, bool isStrong)
{
    const char* blowActionName = actionName;
    mActor = actor;
    mParam = param;
    if (!blowActionName) blowActionName = "BlowDown";
    f32 y = sead::Vector3f::ez.y;
    f32 z = sead::Vector3f::ez.z;
    mBlowDir.x = sead::Vector3f::ez.x;
    mBlowDir.y = y;
    mBlowDir.z = z;
    EnemyStateBlowDownParam* param2 = mParam;
    mMsg = 0;
    mActionName = blowActionName;
    if (!param2) mParam = isStrong ? &sEnemyStateBlowDownParamStrong : &sEnemyStateBlowDownParamDefault;
    initNerve(&sEnemyStateBlowDownNrvBlowDown, 0);
}

void EnemyStateBlowDownNrvBlowDown::execute(al::NerveKeeper* a1)
{
    f32 friction;
    EnemyStateBlowDown* host = (EnemyStateBlowDown*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::tryStartAction(host->mActor, host->mActionName);
    bool isGround = al::isOnGround(host->mActor, 0);
    al::LiveActor* actor = host->mActor;
    EnemyStateBlowDownParam* param = host->mParam;
    if (isGround) {
        friction = param->mGroundFriction;
    } else {
        al::addVelocityToGravity(actor, param->mGravity);
        actor = host->mActor;
        friction = host->mParam->mAirFriction;
    }
    al::scaleVelocity(actor, friction);
    if (!al::isStep((al::IUseNerve*)host, host->mParam->mDownStep) && (!al::isGreaterStep((al::IUseNerve*)host, host->mParam->mWallDownStep) || !al::isCollidedWall(host->mActor))) return;
    al::startHitReactionDeath(host->mActor);
    host->kill();
}
