#include "Layout/GuideView3DInvalidate.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/GuideView3D.hpp"
#include "Library/Layout/LayoutHide.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/GuideView3DNrvHide.hpp"
#include "Library/Nerve/GuideView3DNrvInvalid.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "System/StaticInitializersPackunFire.hpp"

void GuideView3D::invalidate()
{
    al::hideLayout(this);
    al::setNerve((al::LiveActor*)this, &sGuideView3DNrvInvalid);
}

void GuideView3D::validate()
{
    al::setNerve((al::LiveActor*)this, &sGuideView3DNrvHide);
}
