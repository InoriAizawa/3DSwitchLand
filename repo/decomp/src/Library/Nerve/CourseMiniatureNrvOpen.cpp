#include "Library/Nerve/CourseMiniatureNrvOpen.hpp"

#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/CourseMiniatureNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Scene/CourseMiniature.hpp"
#include "Scene/CourseMiniatureReaction.hpp"

void CourseMiniatureNrvOpen::execute(al::NerveKeeper* a1)
{
    CourseMiniature* host = (CourseMiniature*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host->mModel, "Open");
    if (!al::isActionEnd(host->mModel)) return;
    al::tryStartAction(host->mModel, "OpenWait");
    al::setNerve(host, &sCourseMiniatureNrvWait);
}
