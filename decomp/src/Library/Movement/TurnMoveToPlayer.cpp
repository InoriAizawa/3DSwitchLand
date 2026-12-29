#include "Library/Movement/TurnMoveToPlayer.hpp"

#include "Boss/BunbunParam.hpp"
#include "Library/LiveActor/ActorFaceToTarget.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Movement/WalkAndTurnToDirection.hpp"
#include "Math/Vector.hpp"
#include "Save/GameDataFileReset.hpp"
#include "Types.hpp"

void rp::walkAndTurnToPlayer(al::LiveActor* actor, al::ActorParamMove* param)
{
    sead::Vector3f vector;
    sead::Vector3f toPlayer;
    sead::Vector3f* playerTrans = &rp::tryGetPlayerTrans(actor);
    f32 moveAccel = param->mMoveAccel;
    f32 gravity = param->mGravity;
    f32 moveFriction = param->mMoveFriction;
    f32 turnSpeedDegree = param->mTurnSpeedDegree;
    sead::Vector3f* vector3f2 = playerTrans;
    vector.setSub(*vector3f2, al::getTrans(actor));
    toPlayer = vector;
    al::walkAndTurnToDirection(actor, al::getFrontPtr(actor), toPlayer, moveAccel, gravity, moveFriction, turnSpeedDegree);
}
