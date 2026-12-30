#include "Library/Nerve/BlockStateNoteNrvReaction.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Movement/DampedWave.hpp"
#include "Library/Nerve/BlockStateNoteNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/BlockNote.hpp"
#include "MapObj/BlockStateNote.hpp"
#include "Types.hpp"

void BlockStateNoteNrvReaction::execute(al::NerveKeeper* a1)
{
    BlockStateNote* host = (BlockStateNote*)a1->mHost;
    f32 x = al::calcNerveRate((al::IUseNerve*)host, 0, 0xF);
    f32 reactionHeight = host->mReactionHeight;
    al::moveTransDampedWave(host->mActor, host->mStartTrans, host->mHitDir, x, reactionHeight, reactionHeight, 2.0f);
    if (al::isFirstStep((al::IUseNerve*)host)) al::startHitReaction(host->mActor, "\222\145\202\335" /* 弾み */);
    if (!al::isGreaterStep((al::IUseNerve*)host, 0xF)) return;
    al::setNerve((al::LiveActor*)host, &sBlockStateNoteNrvWait);
}
