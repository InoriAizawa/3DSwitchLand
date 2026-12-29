#include "Enemy/EnemyStateDownAction.hpp"

#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/EnemyStateDownActionNrvDown.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "System/StaticInitializersCounterMii.hpp"

EnemyStateDownAction::EnemyStateDownAction(al::LiveActor* actor)
{
    mActor = actor;
    initNerve(&sEnemyStateDownActionNrvDown, 0);
}
