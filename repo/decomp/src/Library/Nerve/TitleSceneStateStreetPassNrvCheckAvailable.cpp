#include "Library/Nerve/TitleSceneStateStreetPassNrvCheckAvailable.hpp"

#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/TitleSceneStateStreetPassNrvCreate.hpp"
#include "Library/Nerve/TitleSceneStateStreetPassNrvEula.hpp"
#include "Library/Nerve/TitleSceneStateStreetPassNrvParentalLock.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Sound/SoundName.hpp"
#include "Scene/TitleSceneStateStreetPass.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"

void TitleSceneStateStreetPassNrvCheckAvailable::execute(al::NerveKeeper* a1)
{
    TitleSceneStateStreetPass* host = (TitleSceneStateStreetPass*)a1->mHost;
    if (rp::isStreetPassRestrictedByParentalControl()) {
        al::setNerve((al::LiveActor*)host, &sTitleSceneStateStreetPassNrvParentalLock);
        return;
    }
    if ((rp::isEulaAgreed() ^ 1) == 0) {
        al::setNerve((al::LiveActor*)host, &sTitleSceneStateStreetPassNrvCreate);
        return;
    }
    al::setNerve((al::LiveActor*)host, &sTitleSceneStateStreetPassNrvEula);
}
