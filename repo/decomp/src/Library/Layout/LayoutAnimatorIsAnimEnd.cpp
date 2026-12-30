#include "Library/Layout/LayoutAnimatorIsAnimEnd.hpp"

#include "Layout/WipeRing.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Nw/AnimTransform.hpp"
#include "Types.hpp"

bool al::isLayoutAnimEnd(al::LayoutActor* actor)
{
    return al::getMainAnimator(actor)->isAnimEnd();
}

bool al::LayoutAnimator::isAnimEnd()
{
    s32 v;
    if (!(mFrame < 0.0f)) {
        s32 frameSize = mAnimTransform->getFrameSize();
        if (!(mFrame >= (f32)(u32)frameSize)) {
            v = 0;
            return v;
        }
    }
    v = 1;
    return v;
}
