#include "Library/Nerve/BlockStateNoteNrvWait.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/BlockStateNote.hpp"
#include "Player/PuppetControl.hpp"
#include "Types.hpp"

void BlockStateNoteNrvWait::execute(al::NerveKeeper* a1)
{
    s32 jumpInputTimer;
    BlockStateNote* host = (BlockStateNote*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::tryStartAction(host->mActor, "Wait");
    if (rp::isPadTriggerJump(0)) {
        jumpInputTimer = 5;
        host->mJumpInputTimer = jumpInputTimer;
    } else {
        jumpInputTimer = host->mJumpInputTimer;
        if (jumpInputTimer <= 0) goto L14;
    }
    host->mJumpInputTimer = jumpInputTimer - 1;
L14:;
    if (!host->mPuppet) return;
    rp::endPuppetAndNull(&host->mPuppet, NULL);
}
