#include "Library/Nerve/TentenNrvWalk.hpp"

#include "Enemy/Kameck.hpp"
#include "Enemy/Tenten.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void TentenNrvWalk::execute(al::NerveKeeper* a1)
{
    sead::Vector3f railDir;
    sead::Vector3f frontDir;
    Tenten* host = (Tenten*)a1->mHost;
    al::moveSyncRail(host, host->mSpeed);
    sead::Vector3f* vector3f = &al::getRailDir(host);
    f32 x5 = vector3f->x;
    f32 y = vector3f->y;
    railDir.z = vector3f->z;
    railDir.x = x5;
    railDir.y = y;
    if (!al::isLoopRail(host)) railDir.setMul(railDir, -1.0f);
    if (!host->mIsFaceFront) {
        al::turnQuatToDirection(host, railDir, 15.0f);
        return;
    }
    frontDir = *&sead::Vector3f::ez;
    al::turnQuatToDirection(host, frontDir, 15.0f);
}
