#include "Library/Nerve/SeesawMapPartsNrvWait.hpp"

#include "Library/Cfl/CflShape.hpp"
#include "Library/Nerve/SlideMapPartsNrvStandBy.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/SeesawMapParts.hpp"
#include "MapObj/SlideMapParts.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"

void SlideMapParts::startByStageSwitch()
{
    if (!al::isNerve(this, &sSlideMapPartsNrvStandBy)) return;
    if (mDelayTime <= 0) {
        al::startNerveAction(this, "Wait");
        return;
    }
    al::startNerveAction(this, "Delay");
}

void SeesawMapPartsNrvWait::execute(al::NerveKeeper* a1)
{
    ((SeesawMapParts*)a1->mHost)->exeWait();
}

const char* SlideMapPartsNrvStandBy::vf08()
{
    return "StandBy";
}

void SlideMapPartsNrvStandBy::execute(al::NerveKeeper* a1)
{

}

const char* SeesawMapPartsNrvWait::vf08()
{
    return "Wait";
}
