#include "Library/Nerve/KeyMoveMapPartsNrvDisappear.hpp"

#include "Item/ItemAppearPopUpAbove.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/HitReactionStartOnly.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/KeyMoveMapPartsNrvStandBy.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/KeyMoveMapParts.hpp"
#include "System/StaticInitializersCecBox.hpp"

void KeyMoveMapParts::start()
{
    if (!al::isNerve(this, &sKeyMoveMapPartsNrvStandBy)) return;
    if (mIsUseReaction) al::startHitReactionStart(this);
    if (mIsInvalidateClipping) al::invalidateClipping(this);
    if (!al::isExistAction(this, "MoveSign")) {
        al::startNerveAction(this, "Wait");
        return;
    }
    al::startNerveAction(this, "Activate");
}

const char* KeyMoveMapPartsNrvStandBy::vf08()
{
    return "StandBy";
}

void KeyMoveMapPartsNrvStandBy::execute(al::NerveKeeper* a1)
{

}

const char* KeyMoveMapPartsNrvDisappear::vf08()
{
    return "Disappear";
}

void KeyMoveMapPartsNrvDisappear::execute(al::NerveKeeper* a1)
{
    KeyMoveMapParts* host = (KeyMoveMapParts*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::startHitReactionDisappear(host);
    host->kill();
}
