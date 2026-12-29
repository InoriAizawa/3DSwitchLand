#include "Library/Nerve/ItemStateScaleNrvAppear.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemStateScale.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/ItemStateScaleNrvWait.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"

f32 al::easeOutElastic(f32 rate, f32 start, f32 end, f32 amplitude, f32 frequency)
{
    f32 restRate = 1.0f - rate;
    f32 easedRate = 1.0f - restRate * restRate * (restRate * restRate) + sinF((rate + frequency * (rate * rate * (rate * rate))) * 3.1415927f) * (amplitude * restRate);
    if (easedRate < 0.0f) {
        easedRate = 0.0f;
    } else if (easedRate > 1.0f) {
        easedRate = 1.0f;
    }
    return (1.0f - easedRate) * start + end * easedRate;
}

void ItemStateScaleNrvAppear::execute(al::NerveKeeper* a1)
{
    ItemStateScale* host = (ItemStateScale*)a1->mHost;
    host->mVelocityY = 0.0f;
    f32 rate = al::calcNerveRate((al::IUseNerve*)host, host->mParam->mAppearSteps);
    f32 scaleY = al::easeOutElastic(rate, 1.0f, host->mParam->mAppearScaleStart, 0.3f, 4.0f);
    host->mScale.y = scaleY;
    f32 scaleXZ = __builtin_sqrtf(1.0f / scaleY);
    host->mScale.x = scaleXZ;
    host->mScale.z = scaleXZ;
    if (!al::isGreaterStep((al::IUseNerve*)host, host->mParam->mAppearSteps)) return;
    al::setNerve((al::LiveActor*)host, &sItemStateScaleNrvWait);
}
