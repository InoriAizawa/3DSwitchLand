#include "Library/Layout/SimpleLayoutAppearWaitEnd.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/ButtonBack.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutAnimatorIsAnimEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nerve/al__SimpleLayoutAppearWaitEndNrvAppear.hpp"
#include "Library/Nerve/al__SimpleLayoutAppearWaitEndNrvWait.hpp"
#include "Raw.hpp"
#include "Scene/SceneUtil.hpp"

void al::SimpleLayoutAppearWaitEnd::appear()
{
    al::startLayoutAnim(this, "Appear");
    al::LayoutActor::appear();
    al::setNerve((al::LiveActor*)this, &sSimpleLayoutAppearWaitEndNrvAppear);
}

al::SimpleLayoutAppearWaitEnd::SimpleLayoutAppearWaitEnd(const char* name, const char* archiveName, const al::LayoutInitInfo& info, const char* suffix)
    : al::LayoutActor(name)
{
    al::initLayoutActor(this, info, archiveName, suffix);
    initNerve(&sSimpleLayoutAppearWaitEndNrvAppear, 0);
}

void al::SimpleLayoutAppearWaitEndNrvWait::execute(al::NerveKeeper* a1)
{
    al::SimpleLayoutAppearWaitEnd* host = (al::SimpleLayoutAppearWaitEnd*)a1->mHost;
    if (al::isFirstStep(host)) al::startLayoutAnim(host, "Wait");
}

void al::SimpleLayoutAppearWaitEndNrvAppear::execute(al::NerveKeeper* a1)
{
    al::SimpleLayoutAppearWaitEnd* host = (al::SimpleLayoutAppearWaitEnd*)a1->mHost;
    if (!al::isLayoutAnimEnd(host)) return;
    al::setNerve((al::LiveActor*)host, &sSimpleLayoutAppearWaitEndNrvWait);
}
