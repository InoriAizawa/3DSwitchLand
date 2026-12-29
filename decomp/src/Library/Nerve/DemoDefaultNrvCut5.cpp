#include "Library/Nerve/DemoDefaultNrvCut5.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Demo/DemoDefault.hpp"
#include "Demo/DemoSceneObjHolderCut.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/PhotoLayout.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/DemoDefaultNrvCut1.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Save/WorldOpen.hpp"

void DemoDefaultNrvCut5::execute(al::NerveKeeper* a1)
{
    DemoDefault* host = (DemoDefault*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        PhotoLayout* photo = host->mSceneObjHolder->mPhoto;
        photo->appear();
    }
    host->tryShakePhoto();
    if (!al::isPadTriggerA(0)) return;
    host->mSceneObjHolder->mPhoto->startEnd();
    al::setNerve((al::LiveActor*)host, &sDemoDefaultNrvCut1);
}
