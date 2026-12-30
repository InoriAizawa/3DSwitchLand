#include "Layout/WipeHolderCloseEndSoftReset.hpp"
#include "Sequence/ProductStateStageSceneInit.hpp"

void WipeHolder::killSoftReset()
{
    mFadeSoftReset->kill();
}

void WipeHolder::tryStartCloseBox()
{
    if (mFadeSoftReset->isActive() || isAnyActive()) return;
    mWipeBox->tryStartClose(-1);
}
