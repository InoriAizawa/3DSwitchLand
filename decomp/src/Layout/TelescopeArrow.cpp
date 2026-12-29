#include "Layout/ButtonBack.hpp"
#include "Layout/TelescopeArrow.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/TelescopeArrowNrvWait.hpp"
#include "Raw.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"
#include "Types.hpp"

TelescopeArrow::TelescopeArrow(const char* name, const al::LayoutInitInfo& info, s32 type)
    : al::LayoutActor(name)
{
    f32 x;
    f32 x2;
    f32* p;
    mOffsetX = -80.0f;
    mOffsetY = 80.0f;
    mNearOffsetZ = 10.0f;
    mFarOffsetZ = -94.0f;
    if (type == 1) {
        x = 22.0f;
        x2 = -106.0f;
        p = &mNearOffsetZ;
    } else {
        if (type != 2) goto L1E;
        x = -140.0f;
        x2 = 140.0f;
        mFarOffsetZ = -148.0f;
        p = &mOffsetX;
    }
    *p = x;
    p[1] = x2;
L1E:;
    al::initLayoutActor(this, info, "GameTelescopeArrow", NULL);
    initNerve(&sTelescopeArrowNrvWait, 0);
    al::LayoutActor::kill();
}
