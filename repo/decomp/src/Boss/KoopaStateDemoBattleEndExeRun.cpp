#include "Boss/Koopa.hpp"
#include "Boss/KoopaFunction.hpp"
#include "Boss/KoopaMoveTrans.hpp"
#include "Boss/KoopaStateDemoBattleEnd.hpp"
#include "Boss/KoopaStateDemoBattleEndParts.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/KoopaStateDemoBattleEndNrvFlinch.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void KoopaStateDemoBattleEnd::exeRun()
{
    if (al::isFirstStep((al::IUseNerve*)this)) al::tryStartAction(mKoopa, "Run");
    sead::Vector3f* moveEndTrans = &mKoopa->getMoveEndTrans();
    sead::Vector3f* moveStartTrans = &mKoopa->getMoveStartTrans();
    f32 x9 = moveEndTrans->x - moveStartTrans->x;
    f32 x10 = moveEndTrans->y - moveStartTrans->y;
    f32 x11 = moveEndTrans->z - moveStartTrans->z;
    s32 runStep = toInt(__builtin_sqrtf(x9 * x9 + x10 * x10 + x11 * x11) * 0.033333335f);
    f32 rate = al::calcNerveRate((al::IUseNerve*)this, runStep);
    Koopa* koopa = mKoopa;
    f32 x16 = rate;
    rp::calcKoopaMoveTrans(al::getTransPtr(koopa), koopa, x16, 0.0f);
    Koopa* koopa2 = mKoopa;
    rp::turnToTargetDegree(koopa2, koopa2->getSwitchTrans(), 10.0f);
    if (!al::isGreaterEqualStep((al::IUseNerve*)this, runStep)) return;
    al::setNerve((al::LiveActor*)this, &sKoopaStateDemoBattleEndNrvFlinch);
}
