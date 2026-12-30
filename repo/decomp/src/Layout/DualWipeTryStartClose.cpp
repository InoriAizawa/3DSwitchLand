#include "Layout/DualWipeTryStartClose.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/WipeHolderCloseEndSoftReset.hpp"
#include "Layout/WipeRing.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/WipeSimple.hpp"
#include "Library/Layout/WipeSimpleNrvCloseTypes.hpp"
#include "Library/Layout/WipeSimpleNrvWaitTypes.hpp"
#include "Library/Layout/WipeSimpleWait.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Types.hpp"

void DualWipe::tryStartClose(s32 step)
{
    mUpperWipe->tryStartClose(step);
    mLowerWipe->tryStartClose(step);
}

void al::WipeSimple::tryStartClose(s32 step)
{
    if (!mIsAlive || (!al::isNerve((al::LiveActor*)this, &sWipeSimpleNrvClose) && !al::isNerve((al::LiveActor*)this, &sWipeSimpleNrvWait))) {
        mFrameNum = step;
        al::LayoutActor::appear();
        al::startLayoutAnim(this, "Appear");
        if (mFrameNum > 0) {
            f32 x17 = al::getLayoutAnimFrameMax(this);
            al::setLayoutAnimFrameRate(this, x17 / (f32)mFrameNum);
        } else {
            al::setLayoutAnimFrameRate(this, 1.0f);
        }
        al::setNerve((al::LiveActor*)this, &sWipeSimpleNrvClose);
    }
}
