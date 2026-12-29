#include "Library/Nerve/BugNrvMoveNear.hpp"

#include "Boss/KoopaFunction.hpp"
#include "Enemy/Bug.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorFaceToTarget.hpp"
#include "Library/LiveActor/ActorShowModel.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Movement/TurnMoveToPlayer.hpp"
#include "Library/Nerve/BugNrvMoveEnd.hpp"
#include "Library/Nerve/BugNrvMoveFar.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/Grass.hpp"
#include "Math/Vector.hpp"
#include "System/StaticInitializersPoo.hpp"
#include "Types.hpp"

void BugNrvMoveNear::execute(al::NerveKeeper* a1)
{
    sead::Vector3f trans;
    Bug* host = (Bug*)a1->mHost;
    rp::walkAndTurnToPlayer(host, host->mParam->mNearMove);
    sead::Vector3f* vector3f = &al::getTrans(host);
    f32 x5 = vector3f->x;
    f32 y = vector3f->y;
    trans.z = vector3f->z;
    trans.x = x5;
    trans.y = y;
    f32 baseY = host->mInitPosition.y;
    trans.y = baseY + (y - baseY) * 0.9f;
    al::setTrans(host, trans);
    s32 v5 = host->mMoveTime - 1;
    host->mMoveTime = v5;
    if (v5 <= 0 || rp::isPlayerStatueOnGround()) {
        al::setNerve(host, &sBugNrvMoveEnd);
        return;
    }
    if (al::isNear(host, rp::getPlayerPos(), 350.0f)) return;
    al::setNerve(host, &sBugNrvMoveFar);
}
