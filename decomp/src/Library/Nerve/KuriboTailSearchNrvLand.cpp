#include "Library/Nerve/KuriboTailSearchNrvLand.hpp"

#include "Enemy/KuriboTailSearch.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Collision/ColliderCheckPos.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Math/MomentRollBall.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/KuriboTailSearchNrvAttack.hpp"
#include "Library/Nerve/KuriboTailSearchNrvJumpWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"
#include "System/StaticInitializersTaskThread.hpp"

void KuriboTailSearchNrvLand::execute(al::NerveKeeper* a1)
{
    KuriboTailSearch* host = (KuriboTailSearch*)a1->mHost;
    if (al::isFirstStep(host)) {
        sead::Vector3f* velocity = &al::getVelocity(host);
        sead::Vector3f* groundNormal = &al::getOnGroundNormal(host, 5);
        al::parallelizeVec(al::getVelocityPtr(host), *groundNormal, *velocity);
        al::tryStartAction(host, "Land");
    }
    if (!host->updateVelocity()) {
        al::setNerve(host, &sKuriboTailSearchNrvJumpWait);
        return;
    }
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sKuriboTailSearchNrvAttack);
}
