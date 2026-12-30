#include "Layout/HomeNixSign.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/ButtonBack.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutAnimatorIsAnimEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/HomeNixSignNrvInOut.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Raw.hpp"

void HomeNixSign::appear()
{
    al::startLayoutAnim(this, "InOut");
    al::LayoutActor::appear();
    al::setNerve((al::LiveActor*)this, &sHomeNixSignNrvInOut);
}

HomeNixSign::HomeNixSign(const char* name, const char* archiveName, const al::LayoutInitInfo& info, const char* suffix)
    : al::LayoutActor(name)
{
    al::initLayoutActor(this, info, archiveName, suffix);
    initNerve(&sHomeNixSignNrvInOut, 0);
    al::LayoutActor::kill();
}

void HomeNixSignNrvInOut::execute(al::NerveKeeper* a1)
{
    HomeNixSign* host = (HomeNixSign*)a1->mHost;
    if (!al::isLayoutAnimEnd(host)) return;
    host->kill();
}
