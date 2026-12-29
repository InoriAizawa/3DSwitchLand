#include "MapObj/SnowCover.hpp"

#include "Enemy/HitSensor.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/PartsModel.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/SnowCoverNrvThaw.hpp"
#include "Library/Nerve/SnowCoverNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"
#include "Types.hpp"

bool SnowCover::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool v = al::isNerve(this, &sSnowCoverNrvWait);
    if (v) {
        v = al::isMsgPlayerFireBallAttack(msg);
        if (v) {
            al::setNerve(this, &sSnowCoverNrvThaw);
            v = true;
        }
    }
    return v;
}

SnowCover::SnowCover(const sead::SafeString& name)
    : al::PartsModel(name.cstr())
{
    al::initNerve(this, &sSnowCoverNrvWait, 0);
}

void SnowCoverNrvThaw::execute(al::NerveKeeper* a1)
{
    SnowCover* host = (SnowCover*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Thaw");
    if (!al::isActionEnd(host)) return;
    host->kill();
}

void SnowCoverNrvWait::execute(al::NerveKeeper* a1)
{

}
