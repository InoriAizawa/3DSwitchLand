#include "Layout/WipeHolderCloseEndSoftReset.hpp"
#include "Library/Layout/WipeSimple.hpp"

void DualWipe::closeEnd()
{
    mUpperWipe->startWait();
    mLowerWipe->startWait();
}
