#include "Layout/WipeHolderCloseEndSoftReset.hpp"
#include "Sequence/ProductStateStageSceneInit.hpp"

void WipeHolder::tryStartCloseKinopio()
{
    if (mFadeSoftReset->isActive() || isAnyActive()) return;
    mWipeKinopio->tryStartClose(-1);
}
