#include "Layout/WipeRing.hpp"
#include "Library/Clipping/ViewFrustum.hpp"
#include "Library/Nw/Layout.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern s32 data_003A9784;
extern s32 data_003A9788;

// Puts the animations' frames into the panes and works out their matrices.
void al::LayoutKeeper::calcAnim()
{
    al::LayoutAnimator* mainAnimator = mMainAnimator;
    if (mainAnimator) mainAnimator->applyFrame();
    nw::lyt::Layout* layout = mLayout;
    layout->animate(0);
    void** ptrs = mPaneGroups.mPtrs;
    void** ptrsEnd = &ptrs[mPaneGroups.mPtrNum];
    s32 function = data_003A9784;
    s32 adjust = data_003A9788;
    while (ptrs != ptrsEnd) {
        s32 paneGroup = (s32)((u8*)*ptrs + (adjust >> 1));
        ((void (*)(s32, s32))((adjust & 1) == 0 ? function : field<s32>(field<s32>(paneGroup, 0x0), function)))(paneGroup, paneGroup);
        ptrs = &ptrs[1];
    }
    nw::lyt::Layout* drawLayout = mLayout;
    drawLayout->calculateMtx(mDrawInfo);
}
