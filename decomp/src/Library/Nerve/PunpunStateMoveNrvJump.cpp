#include "Library/Nerve/PunpunStateMoveNrvJump.hpp"

#include "Boss/PunpunBoomerang.hpp"
#include "Boss/PunpunMovePoint.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Boss/PunpunStateMove.hpp"
#include "Boss/PunpunStateMoveParam.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorOnGroundStep.hpp"
#include "Library/LiveActor/ActorStateParabolicMove.hpp"
#include "Library/LiveActor/ActorTurnVec.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nerve/al__ActorStateParabolicMoveNrvMove.hpp"
#include "MapObj/NoteObj.hpp"
#include "Math/Vector.hpp"
#include "System/Application.hpp"
#include "System/StaticInitializersCecBox.hpp"
#include "Types.hpp"

void PunpunStateMoveNrvJump::execute(al::NerveKeeper* a1)
{
    sead::Vector3f targetPos;
    PunpunStateMove* host = (PunpunStateMove*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        al::tryStartAction(host->mActor, "Jump");
        al::tryStartAction(host->mBoomerang, "Jump");
        al::tryStartAction(al::getShadow(host->mBoomerang, "Body"), "Jump");
        targetPos = (*host->mCurrentPoint)->mTrans;
        PunpunStateMoveParam* param = host->mParam;
        host->mParabola->start(targetPos, *param->mJumpHeight, *param->mJumpSpeed);
        sead::Vector3f* vector3f = al::getFrontPtr(host->mActor);
        al::turnVecToTarget(host->mActor, vector3f, targetPos, 180.0f);
    }
    host->mParabola->updateNerve();
    al::addVelocityToGravity(host->mActor, 1.0f);
    if (!host->mParabola->isPassedTop()) return;
    al::tryStartAction(host->mActor, "JumpEnd");
    al::setNerve((al::LiveActor*)host, &sPunpunStateMoveNrvFall);
}

bool al::ActorStateParabolicMove::isPassedTop()
{
    s32 v3;
    if (al::isNerve((al::LiveActor*)this, &sActorStateParabolicMoveNrvMove)) {
        s32 moveTime = mMoveTime;
        if (al::isGreaterEqualStep((al::IUseNerve*)this, (s32)(moveTime + ((u32)moveTime >> 0x1F)) >> 1)) {
            v3 = 1;
            return v3;
        }
    }
    v3 = 0;
    return v3;
}
