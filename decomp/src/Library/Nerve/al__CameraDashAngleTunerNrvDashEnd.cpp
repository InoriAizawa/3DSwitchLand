#include "Library/Nerve/al__CameraDashAngleTunerNrvDashEnd.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Camera/CameraDashAngleTuner.hpp"
#include "Library/Camera/CameraDashAngleTunerUpdate.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nerve/al__CameraDashAngleTunerNrvDash.hpp"
#include "Library/Nerve/al__CameraDashAngleTunerNrvDashStart.hpp"
#include "Library/Nerve/al__CameraDashAngleTunerNrvWait.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerVelocityGet.hpp"
#include "Types.hpp"
#include "Util/PadHoldUtil.hpp"

void al::CameraDashAngleTunerNrvDashEnd::execute(al::NerveKeeper* a1)
{
    al::CameraDashAngleTuner* host = (al::CameraDashAngleTuner*)a1->mHost;
    sead::Vector3f* velocity = rp::getPlayerVelocity();
    f32 x = velocity->x;
    f32 y = velocity->y;
    f32 z = velocity->z;
    bool isWaitEnd = al::isGreaterStep((al::IUseNerve*)host, __builtin_sqrtf(x * x + y * y + z * z) > 1.0f ? 0x1E : 0xA);
    if (isWaitEnd) {
        al::setNerve((al::LiveActor*)host, &sCameraDashAngleTunerNrvWait);
        return;
    }
    bool isHoldDash = rp::isPadHoldDash(0);
    if (!isHoldDash) return;
    al::setNerve((al::LiveActor*)host, &sCameraDashAngleTunerNrvDash);
}
