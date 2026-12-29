#include "Library/Nerve/BoomerangBrosStateAttackNrvAttack2ndEnd.hpp"

#include "Enemy/BoomerangBrosStateAttack.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/BoomerangBrosStateAttackNrvAttackEnd.hpp"
#include "Library/Nerve/BoomerangBrosStateAttackNrvAttackWait.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Sequence/CourseSelectStateStartFunction.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"

void BoomerangBrosStateAttackNrvAttack2ndEnd::execute(al::NerveKeeper* a1)
{
    BoomerangBrosStateAttackNrvAttackWait* boomerangBrosStateAttackNrvAttackWait;
    BoomerangBrosStateAttack* host = (BoomerangBrosStateAttack*)a1->mHost;
    if (al::isNerve((al::LiveActor*)host, &sBoomerangBrosStateAttackNrvAttack2ndEnd) && !host->mBoomerangHolder->isExistThrownWeapon()) {
        host->kill();
        return;
    }
    if (!al::isActionEnd(host->mActor)) return;
    if (al::isNerve((al::LiveActor*)host, &sBoomerangBrosStateAttackNrvAttackEnd)) {
        boomerangBrosStateAttackNrvAttackWait = &sBoomerangBrosStateAttackNrvAttackWait;
    } else {
        boomerangBrosStateAttackNrvAttackWait = (BoomerangBrosStateAttackNrvAttackWait*)&sBoomerangBrosStateAttackNrvWaitReturn;
    }
    al::setNerve((al::LiveActor*)host, boomerangBrosStateAttackNrvAttackWait);
}
