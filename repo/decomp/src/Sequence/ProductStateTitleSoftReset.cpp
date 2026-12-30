#include "Layout/WindowConfirm.hpp"
#include "Layout/WindowConfirmSingle.hpp"
#include "Sequence/ProductStateTitle.hpp"

void ProductStateTitle::killForSoftReset()
{
    kill();
    WindowConfirm* windowConfirm = mWindowConfirm;
    windowConfirm->kill();
    WindowConfirmSingle* windowConfirmSingle = mWindowConfirmSingle;
    windowConfirmSingle->kill();
    mIsRemoveAllFile = false;
}
