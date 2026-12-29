#include "Item/ItemAppear.hpp"
#include "Layout/PhotoLayout.hpp"
#include "Layout/PhotoLayoutEnableSkip.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PhotoLayoutNrvWait.hpp"

void PhotoLayout::startWait()
{
    al::setNerve((al::LiveActor*)this, &sPhotoLayoutNrvWait);
}
