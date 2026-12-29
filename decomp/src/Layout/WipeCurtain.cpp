#include "Layout/WipeCurtain.hpp"

#include "Layout/ButtonBack.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WipeCurtainNrvClose.hpp"
#include "Raw.hpp"
#include "System/StaticInitializersCounterMii.hpp"
#include "Types.hpp"

WipeCurtain::WipeCurtain(const char* name, const al::LayoutInitInfo& info)
    : al::LayoutActor(name)
{
    mTime = 0;
    mIsClearTimeNew = false;
    initNerve(&sWipeCurtainNrvClose, 0);
    al::initLayoutActor(this, info, "WipeCurtain", NULL);
    al::createPaneGroup(this, "WipeCurtain", 1);
    al::createPaneGroup(this, "CourseInfo", 1);
    al::createPaneGroup(this, "BestTime", 1);
}
