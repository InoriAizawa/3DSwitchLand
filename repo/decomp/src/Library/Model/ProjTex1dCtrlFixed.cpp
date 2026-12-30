#include "Library/Model/ProjTex1dCtrlFixed.hpp"

#include "Library/Model/ProjTex1dCtrlFollowTransY.hpp"
#include "Types.hpp"

al::ProjTex1dCtrlFixed::ProjTex1dCtrlFixed(f32 offset, f32 heightScale)
{
    mOffset = offset;
    mHeightScale = heightScale;
}

void al::ProjTex1dCtrlFixed::update()
{
    al::sendProjTex1dMatrix(mOffset, mHeightScale);
}

s32 al::ProjTex1dCtrlFixed::vf04()
{
    return 0;
}
