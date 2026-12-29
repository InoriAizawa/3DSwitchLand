#include "Library/Layout/SimpleLayoutAppearWait.hpp"

#include "Layout/ButtonBack.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/al__SimpleLayoutAppearWaitNrvAppear.hpp"
#include "Raw.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"

void al::SimpleLayoutAppearWait::appear()
{
    al::startLayoutAnim(this, "Appear");
    al::LayoutActor::appear();
}

al::SimpleLayoutAppearWait::SimpleLayoutAppearWait(const char* name, const char* archiveName, const al::LayoutInitInfo& info)
    : al::LayoutActor(name)
{
    al::initLayoutActor(this, info, archiveName, NULL);
    initNerve(&sSimpleLayoutAppearWaitNrvAppear, 0);
}
