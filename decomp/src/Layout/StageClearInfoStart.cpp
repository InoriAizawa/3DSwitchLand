#include "Layout/StageClearInfoStart.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/GuideMiiPresent.hpp"
#include "Layout/StageClearInfo.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/SimpleLayoutAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/StageClearInfoNrvAppear.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void StageClearInfo::start()
{
    sead::Vector3f oneUpTrans;
    F2 q1;
    q1 = ((GuideMiiPresent*)mOneUpText)->getRootPaneTrans2D();
    f32 rootPaneTrans2D3 = q1.v[0];
    f32 rootPaneTrans2D4 = q1.v[1];
    oneUpTrans.x = rootPaneTrans2D3;
    oneUpTrans.y = rootPaneTrans2D4;
    oneUpTrans.z = 5.0f;
    al::setLayoutTrans(mOneUpText, oneUpTrans);
    al::setNerve((al::LiveActor*)this, &sStageClearInfoNrvAppear);
}
