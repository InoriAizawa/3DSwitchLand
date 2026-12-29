#include "Library/Nerve/PhotoLayoutNrvAlbumAppear.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/PhotoLayout.hpp"
#include "Layout/PhotoLayoutEnableSkip.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutAnimatorIsAnimEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PhotoLayoutNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void PhotoLayoutNrvAlbumAppear::execute(al::NerveKeeper* a1)
{
    PhotoLayout* host = (PhotoLayout*)a1->mHost;
    if (al::isFirstStep(host)) al::startLayoutAnim(host, "AlbumAppear");
    host->updateMovement();
    if (!al::isLayoutAnimEnd(host)) return;
    al::setNerve((al::LiveActor*)host, &sPhotoLayoutNrvWait);
}
