#include "Library/LiveActor/HitReactionStartOnly.hpp"

#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"

void al::startHitReactionStart(al::LiveActor* actor)
{
    al::startHitReaction(actor, "\212\112\216\156" /* 開始 */);
}
