#include "Boss/Koopa.hpp"
#include "Boss/KoopaMovePointSearch.hpp"
#include "Boss/KoopaMoveTrans.hpp"
#include "Boss/KoopaStateJump.hpp"
#include "Boss/KoopaStatePunch.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/Vector2IsNearZero.hpp"
#include "Library/Nerve/KoopaStateJumpNrvLand.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "Math/Vector.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"
#include "Types.hpp"

void KoopaStateJump::exeJump()
{
    sead::Vector3f endFront;
    if (al::isFirstStep((al::IUseNerve*)this)) {
        decideTarget();
        updateTurnDegree();
    }
    s32 jumpStep = mJumpStep;
    if (!mIsHighJump) {
        f32 jumpRate = al::calcNerveRate((al::IUseNerve*)this, jumpStep);
        Koopa* koopa = mKoopa;
        f32 x17 = jumpRate;
        rp::calcKoopaJumpTrans(al::getTransPtr(koopa), koopa, x17);
    } else {
        f32 highJumpRate = al::calcNerveRate((al::IUseNerve*)this, jumpStep);
        Koopa* koopa2 = mKoopa;
        f32 x26 = highJumpRate;
        rp::calcKoopaMoveTrans(al::getTransPtr(koopa2), koopa2, x26, 600.0f);
    }
    s32 jumpStep2 = mJumpStep;
    if (al::isStep((al::IUseNerve*)this, (s32)(jumpStep2 + ((u32)jumpStep2 >> 0x1F)) >> 1)) updateTurnDegree();
    if (!al::isNearZero(mTurnDegree, 0.001f)) {
        f32 turnDegree = mTurnDegree;
        bool isInArea = mKoopa->isPlayerInArea();
        Koopa* koopa3 = mKoopa;
        if (!isInArea) {
            al::calcFrontDirByQuat(&endFront, koopa3->getMoveEndQuat());
            rp::turnToDirDegree(mKoopa, endFront, turnDegree);
        } else {
            koopa3->turnToTargetFromMovePoint(mPlayerTrans, turnDegree);
        }
    }
    if (!al::isGreaterEqualStep((al::IUseNerve*)this, mJumpStep)) return;
    al::setNerve((al::LiveActor*)this, &sKoopaStateJumpNrvLand);
}
