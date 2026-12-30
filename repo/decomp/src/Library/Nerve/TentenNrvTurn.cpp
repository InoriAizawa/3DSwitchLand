#include "Library/Nerve/TentenNrvTurn.hpp"

#include "Enemy/Kameck.hpp"
#include "Enemy/Tenten.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/TentenNrvWalk.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void TentenNrvTurn::execute(al::NerveKeeper* a1)
{
    sead::Vector3f railDir;
    Tenten* host = (Tenten*)a1->mHost;
    if (al::isFirstStep(host)) al::reverseRail(host);
    sead::Vector3f* vector3f = &al::getRailDir(host);
    f32 x5 = vector3f->x;
    f32 y = vector3f->y;
    railDir.z = vector3f->z;
    railDir.x = x5;
    railDir.y = y;
    if (!al::isLoopRail(host)) railDir.setMul(railDir, -1.0f);
    al::turnQuatToDirection(host, railDir, 10.0f);
    if (al::isGreaterStep(host, 0x19)) al::setNerve(host, &sTentenNrvWalk);
}
