#include "Library/Nerve/BalloonMiiIconNrvWait.hpp"

#include "Layout/BalloonMiiIcon.hpp"
#include "Layout/SpotlightParts.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"

void BalloonMiiIconNrvWait::execute(al::NerveKeeper* a1)
{
    sead::Vector2f layoutPos;
    sead::Vector3f vector2;
    sead::Vector3f layoutTrans;
    sead::Vector3f vector;
    BalloonMiiIcon* host = (BalloonMiiIcon*)a1->mHost;
    layoutPos = *&sead::Vector2f::zero;
    al::calcLayoutPosFromWorldPos(&layoutPos, host->mTargetTrans);
    copy<2>(&layoutTrans, &layoutPos);
    layoutTrans.z = 0.0f;
    vector.setAdd(layoutTrans, host->mOffset);
    vector2 = vector;
    al::setRootPaneTrans(host, vector2);
}
