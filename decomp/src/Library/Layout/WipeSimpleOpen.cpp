#include "Library/Layout/WipeSimpleOpen.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/CommonLayoutHolder.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/WipeSimple.hpp"
#include "Library/Layout/WipeSimpleNrvOpenTypes.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Raw.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Types.hpp"

void rp::openWipe(f32 frames)
{
    CommonLayoutHolder* commonLayoutHolder = rp::getCommonLayoutHolder();
    commonLayoutHolder->mWhiteFadeUpper->startOpen(toInt(frames));
}

void al::WipeSimple::startOpen(s32 frameNum)
{
    mFrameNum = frameNum;
    al::startLayoutAnim(this, "End");
    al::setNerve((al::LiveActor*)this, &sWipeSimpleNrvOpen);
}
