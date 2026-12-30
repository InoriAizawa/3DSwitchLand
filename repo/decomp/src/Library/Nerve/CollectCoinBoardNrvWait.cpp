#include "Library/Nerve/CollectCoinBoardNrvWait.hpp"

#include "Layout/CollectCoinBoard.hpp"
#include "Layout/SpotlightParts.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"

void CollectCoinBoardNrvWait::execute(al::NerveKeeper* a1)
{
    sead::Vector2f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    CollectCoinBoard* host = (CollectCoinBoard*)a1->mHost;
    if (al::isFirstStep(host)) al::startLayoutAnim(host, "Fade");
    al::calcLayoutPosFromWorldPos(&vector4, host->mTargetTrans);
    copy<2>(&vector2, &vector4);
    vector2.z = 0.0f;
    vector.setAdd(vector2, sCollectCoinBoardOffset);
    vector3 = vector;
    al::setLayoutTrans(host, vector3);
}
