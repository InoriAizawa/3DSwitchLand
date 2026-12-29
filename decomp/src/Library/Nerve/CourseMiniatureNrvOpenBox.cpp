#include "Library/Nerve/CourseMiniatureNrvOpenBox.hpp"

#include "Item/ItemAppear.hpp"
#include "Item/ItemAppearPopUpAbove.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/CourseMiniatureNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Scene/CourseMiniature.hpp"
#include "Scene/CourseMiniatureReaction.hpp"

void CourseMiniatureNrvOpenBox::execute(al::NerveKeeper* a1)
{
    const char* actionName;
    CourseMiniature* host = (CourseMiniature*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host->mLockModel, "Open");
    if (!al::isActionEnd(host->mLockModel)) return;
    al::startHitReactionBreak(host->mLockModel);
    al::LiveActor* lockModel = host->mLockModel;
    lockModel->kill();
    al::LiveActor* model = host->mModel;
    model->appear();
    bool isExistOpen = al::isExistAction(host->mModel, "Open");
    al::LiveActor* model2 = host->mModel;
    if (isExistOpen) {
        actionName = "OpenWait";
    } else {
        actionName = al::getModelName(model2);
        model2 = host->mModel;
    }
    al::tryStartAction(model2, actionName);
    al::setNerve(host, &sCourseMiniatureNrvWait);
}
