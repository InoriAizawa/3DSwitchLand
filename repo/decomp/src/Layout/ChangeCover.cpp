#include "Layout/ChangeCoverParts.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/ChangeCover.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutPaneGroupAnimEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/ChangeCoverNrvAppear.hpp"
#include "Library/Nerve/ChangeCoverNrvEnd.hpp"
#include "Library/Nerve/ChangeCoverNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void ChangeCover::appear()
{
    al::startPaneGroupAnim(this, "ChangeCover", "Appear", 0);
    al::LayoutActor::appear();
    al::setNerve((al::LiveActor*)this, &sChangeCoverNrvAppear);
}

bool ChangeCover::tryEnd()
{
    if (!mIsAlive || al::isNerve((al::LiveActor*)this, &sChangeCoverNrvEnd)) return false;
    al::setNerve((al::LiveActor*)this, &sChangeCoverNrvEnd);
    return true;
}

void ChangeCover::setScalePercent(f32 percent)
{
    mScale = percent * 0.01f;
}

ChangeCover::ChangeCover(const char* name, const al::LayoutInitInfo& info)
    : al::LayoutActor(name)
{
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mPlayerPos.x = sead::Vector3f::zero.x;
    mPlayerPos.y = y;
    mPlayerPos.z = z;
    mScale = 1.0f;
    initNerve(&sChangeCoverNrvWait, 0);
    al::initLayoutActor(this, info, "GameChangeCover", NULL);
    al::createPaneGroup(this, "ChangeCover", 2);
}

void ChangeCoverNrvEnd::execute(al::NerveKeeper* a1)
{
    ChangeCover* host = (ChangeCover*)a1->mHost;
    if (al::isFirstStep(host)) al::startPaneGroupAnim(host, "ChangeCover", "End", 0);
    if (!al::isPaneGroupAnimEnd(host, "ChangeCover", 0)) {
        host->updatePos(true);
        return;
    }
    host->kill();
}

void ChangeCoverNrvWait::execute(al::NerveKeeper* a1)
{
    ChangeCover* host = (ChangeCover*)a1->mHost;
    if (al::isFirstStep(host)) al::startPaneGroupAnim(host, "ChangeCover", "Wait", 0);
    host->updatePos(true);
}

void ChangeCoverNrvAppear::execute(al::NerveKeeper* a1)
{
    ChangeCover* host = (ChangeCover*)a1->mHost;
    if (al::isPaneGroupAnimEnd(host, "ChangeCover", 0)) al::setNerve((al::LiveActor*)host, &sChangeCoverNrvWait);
    host->updatePos(al::isFirstStep(host) ^ 1);
}
