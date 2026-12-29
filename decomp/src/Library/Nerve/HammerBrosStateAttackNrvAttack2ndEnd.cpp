#include "Library/Nerve/HammerBrosStateAttackNrvAttack2ndEnd.hpp"

#include "Enemy/HammerBrosStateAttack.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/HammerBrosStateAttackNrvAfterAttack.hpp"
#include "Library/Nerve/HammerBrosStateAttackNrvAttack2nd.hpp"
#include "Library/Nerve/HammerBrosStateAttackNrvAttackEnd.hpp"
#include "Library/Nerve/HammerBrosStateAttackNrvInterval.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void HammerBrosStateAttackNrvAttack2ndEnd::execute(al::NerveKeeper* a1)
{
    HammerBrosStateAttack* host = (HammerBrosStateAttack*)a1->mHost;
    if (al::isActionEnd(host->mActor)) {
        if (al::isNerve((al::LiveActor*)host, &sHammerBrosStateAttackNrvAttackEnd)) {
            al::setNerve((al::LiveActor*)host, &sHammerBrosStateAttackNrvInterval);
            return;
        }
        if (al::isNerve((al::LiveActor*)host, &sHammerBrosStateAttackNrvAttack2ndEnd)) al::setNerve((al::LiveActor*)host, &sHammerBrosStateAttackNrvAfterAttack);
    }
}
