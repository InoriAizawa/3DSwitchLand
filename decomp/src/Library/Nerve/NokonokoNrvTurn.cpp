#include "Library/Nerve/NokonokoNrvTurn.hpp"

#include "Enemy/Kameck.hpp"
#include "Enemy/Nokonoko.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/NokonokoNrvWalk.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Rail/RailPointArg.hpp"
#include "Math/Vector.hpp"

void NokonokoNrvTurn::execute(al::NerveKeeper* a1)
{
    bool v4;
    Nokonoko* host = (Nokonoko*)a1->mHost;
    if (al::isFirstStep(host)) {
        if (!al::isExistRail(host)) {
            sead::Vector3f* vector3f = al::getVelocityPtr(host);
            vector3f->x = 0.0f;
            vector3f->y = 0.0f;
            vector3f->z = 0.0f;
            host->mFrontDir.x = -host->mFrontDir.x;
            host->mFrontDir.y = -host->mFrontDir.y;
            host->mFrontDir.z = -host->mFrontDir.z;
        } else {
            al::reverseRail(host);
        }
    }
    if (!al::isExistRail(host)) {
        v4 = al::turnQuatToDirection(host, host->mFrontDir, 5.0f);
    } else {
        v4 = al::turnToRailDir(host, 5.0f);
    }
    if (!v4) return;
    al::setNerve(host, &sNokonokoNrvWalk);
}
