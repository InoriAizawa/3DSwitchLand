#include "Library/Nerve/ChainNrvBreak.hpp"

#include "Library/LiveActor/ActorVelocityScale.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/Chain.hpp"
#include "MapObj/NoteObj.hpp"

void ChainNrvBreak::execute(al::NerveKeeper* a1)
{
    bool v7;
    Chain* host = (Chain*)a1->mHost;
    if (al::isFirstStep(host)) host->unk68 = al::tryStartActionIfExist(host, "BlowDown");
    al::addVelocityToGravity(host, 4.0f);
    al::scaleVelocity(host, 0.99f);
    if (host->unk68 == 0) {
        v7 = al::isGreaterEqualStep(host, 0x3C);
    } else {
        v7 = al::isActionEnd(host);
    }
    if (!v7) return;
    al::startHitReactionDeath(host);
    host->kill();
}
