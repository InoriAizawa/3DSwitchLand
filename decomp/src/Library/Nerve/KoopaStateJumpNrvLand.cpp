#include "Library/Nerve/KoopaStateJumpNrvLand.hpp"

#include "Boss/Koopa.hpp"
#include "Boss/KoopaJumpKind.hpp"
#include "Boss/KoopaStateJump.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void KoopaStateJumpNrvLand::execute(al::NerveKeeper* a1)
{
    const char* actionName;
    Koopa* koopa;
    KoopaStateJump* host = (KoopaStateJump*)a1->mHost;
    bool v = al::isFirstStep((al::IUseNerve*)host);
    if (v) {
        if (host->mJumpKind == cKoopaJumpKind_ShowOpening && !host->mKoopa->isSwitchPressed()) {
            actionName = "LandSlowly";
            koopa = host->mKoopa;
        } else {
            actionName = "LandNear";
            koopa = host->mKoopa;
        }
        al::tryStartAction(koopa, actionName);
        KoopaJumpKind jumpType = host->mJumpKind;
        if (jumpType == cKoopaJumpKind_Near) {
            al::startHitReaction(host->mKoopa, "\222\205\222\156[\213\337\213\227\227\243\220\355\223\254\216\236]" /* 着地[近距離戦闘時] */);
        } else {
            al::startHitReaction(host->mKoopa, jumpType != cKoopaJumpKind_Far ? "\222\205\222\156[\222\267\213\227\227\243\203\127\203\203\203\223\203\166]" /* 着地[長距離ジャンプ] */ : "\222\205\222\156[\211\223\213\227\227\243\220\355\223\254\216\236]" /* 着地[遠距離戦闘時] */);
        }
    }
    bool v9 = al::isActionEnd(host->mKoopa);
    if (!v9) return;
    host->kill();
}
