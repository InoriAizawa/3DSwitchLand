#include "Library/Nerve/SuperStarNrvAppearPopUpAbove.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/SuperStar.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/SuperStarNrvAppearOnSpot.hpp"
#include "Library/Nerve/SuperStarNrvBound.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Types.hpp"

void SuperStarNrvAppearPopUpAbove::execute(al::NerveKeeper* a1)
{
    sead::Vector3f dir;
    SuperStar* host = (SuperStar*)a1->mHost;
    if (al::updateNerveStateAndNextNerve(host, &sSuperStarNrvBound)) {
        sead::Vector3f* velocity = &al::getVelocity(host);
        f32 x9 = velocity->x;
        f32 y = velocity->y;
        dir.z = velocity->z;
        dir.x = x9;
        dir.y = y;
        if (al::normalizeOrZero(&dir)) al::calcFrontDir(&dir, host);
        al::setVelocityBlowDir(host, dir, 6.0f, 28.0f);
    }
}
