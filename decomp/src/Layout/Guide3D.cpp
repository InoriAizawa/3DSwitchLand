#include "Layout/Guide3D.hpp"

#include "Item/CoinChargerStart.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/ButtonBack.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutAnimatorIsAnimEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/Guide3DNrvAppear.hpp"
#include "Library/Nerve/Guide3DNrvEnd.hpp"
#include "Library/Nerve/Guide3DNrvOn.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Types.hpp"

void Guide3D::appear()
{
    al::LayoutActor::appear();
    al::startLayoutAnim(this, "Appear");
    if (!rp::isView3DEnabled()) {
        al::startPaneGroupAnim(this, "Off", "Off", 0);
    } else {
        al::startPaneGroupAnim(this, "On", "On", 0);
    }
    al::setNerve((al::LiveActor*)this, &sGuide3DNrvAppear);
}

bool Guide3D::tryEnd()
{
    bool isAlive = mIsAlive;
    if (isAlive) {
        if (al::isNerve((al::LiveActor*)this, &sGuide3DNrvEnd)) {
            isAlive = false;
        } else {
            al::setNerve((al::LiveActor*)this, &sGuide3DNrvEnd);
            isAlive = true;
        }
    }
    return isAlive;
}

Guide3D::Guide3D(const al::LayoutInitInfo& info)
    : al::LayoutActor("3D\203\113\203\103\203\150" /* 3Dガイド */)
{
    al::initLayoutActor(this, info, "Guide3D", NULL);
    al::createPaneGroup(this, "On", 1);
    al::createPaneGroup(this, "Off", 1);
    initNerve(&sGuide3DNrvAppear, 0);
}

void Guide3DNrvAppear::execute(al::NerveKeeper* a1)
{
    Guide3DNrvOn* guide3DNrvOn;
    Guide3D* host = (Guide3D*)a1->mHost;
    if (al::isLayoutAnimEnd(host)) {
        al::startLayoutAnim(host, "Wait");
        if (rp::isView3DEnabled()) {
            guide3DNrvOn = &sGuide3DNrvOn;
        } else {
            guide3DNrvOn = (Guide3DNrvOn*)&sGuide3DNrvOff;
        }
        al::setNerve((al::LiveActor*)host, guide3DNrvOn);
    }
}
