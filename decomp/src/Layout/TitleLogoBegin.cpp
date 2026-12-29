#include "Layout/TitleLogoBegin.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/TitleLogo.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/TitleLogoNrvBegin.hpp"
#include "System/StaticInitializersWarpCube.hpp"

void TitleLogo::startBegin()
{
    al::LayoutActor::appear();
    al::startPaneGroupAnim(this, "TitleLogo", "Begin", 0);
    al::setNerve((al::LiveActor*)this, &sTitleLogoNrvBegin);
}
