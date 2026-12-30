#include "Library/Nerve/DemoEndRollFlyControllerNrvReturn.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Demo/DemoEndRollFlyController.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/DemoEndRollFlyControllerNrvEnd.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetFunction.hpp"
#include "Types.hpp"

void DemoEndRollFlyControllerNrvReturn::execute(al::NerveKeeper* a1)
{
    f32 z;
    DemoEndRollFlyController* host = (DemoEndRollFlyController*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        f32 x5 = sead::Vector3f::zero.x;
        f32 y = sead::Vector3f::zero.y;
        host->mVelocity.z = sead::Vector3f::zero.z;
        host->mVelocity.x = x5;
        host->mVelocity.y = y;
        f32 y2 = host->mOffset.y;
        z = host->mOffset.z;
        host->mReturnOffset.x = host->mOffset.x;
        host->mReturnOffset.y = y2;
        host->mReturnOffset.z = z;
    }
    al::lerpVec(&host->mOffset, host->mReturnOffset, sead::Vector3f::zero, al::calcNerveSmoothRate((al::IUseNerve*)host, host->mReturnTime));
    if (host->mIsSpin && al::isActionEnd(host->mPlayer)) {
        al::tryStartAction(host->mPlayer, "DemoEndRollB");
        al::tryStartAction(host->mPeach, "DemoEndRollB");
        host->mIsSpin = false;
    }
    host->updateTrans();
    if (!al::isGreaterEqualStep((al::IUseNerve*)host, host->mReturnTime)) return;
    al::setNerve((al::LiveActor*)host, &sDemoEndRollFlyControllerNrvEnd);
}
