#include "Library/Nerve/CourseMiniatureNrvWait.hpp"

#include "Library/LiveActor/ActorAddRotateY.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/EntranceCameraObj.hpp"
#include "Scene/CourseMiniature.hpp"

void CourseMiniatureNrvWait::execute(al::NerveKeeper* a1)
{
    CourseMiniature* host = (CourseMiniature*)a1->mHost;
    al::LiveActor* lockModel = host->mLockModel;
    al::LiveActor* shownModel = host->mModel;
    if (lockModel && al::isAlive(lockModel) != 0) {
        shownModel = host->mLockModel;
    } else {
        al::LiveActor* emptyModel = host->mEmptyModel;
        if (emptyModel && al::isAlive(emptyModel) != 0) shownModel = host->mEmptyModel;
    }
    al::addRotateY(shownModel, host->mRotateSpeed);
    al::LiveActor* flagModel = host->mFlagModel;
    if (!flagModel || al::isAlive(flagModel) == 0) return;
    al::addRotateY(host->mFlagModel, host->mRotateSpeed);
}
