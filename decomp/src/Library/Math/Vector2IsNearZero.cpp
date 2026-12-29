#include "Library/Math/Vector2IsNearZero.hpp"

#include "Library/Area/AreaObj.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Stage/StageSwitchAccesser.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchKind.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

bool al::isNearZero(const sead::Vector2f& vector, f32 tolerance)
{
    f32 x = vector.x;
    f32 y = vector.y;
    return x * x + y * y < tolerance * tolerance ? 1 : 0;
}

void al::offStageSwitchB(al::IUseStageSwitch* user)
{
    al::StageSwitchAccesser* stageSwitchAccesser;
    al::StageSwitchKeeper* stageSwitchKeeper = user->getStageSwitchKeeper();
    if (!stageSwitchKeeper) {
        stageSwitchAccesser = NULL;
    } else {
        al::StageSwitchAccesser* stageSwitchAccesser2 = stageSwitchKeeper->getStageSwitchAccesser(cStageSwitchKind_B);
        stageSwitchAccesser = stageSwitchAccesser2;
        if (!stageSwitchAccesser) return;
        stageSwitchAccesser2->isTypeKillDeadOn();
    }
    al::StageSwitchAccesser* stageSwitchAccesser3 = stageSwitchAccesser;
    if (stageSwitchAccesser3) stageSwitchAccesser3->offSwitch();
}
