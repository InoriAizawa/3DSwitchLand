#include "Library/Nerve/Guide3DNrvOff.hpp"

#include "Item/CoinChargerStart.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/Guide3D.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/Guide3DNrvOn.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/IUseAudioKeeper.hpp"

void Guide3DNrvOff::execute(al::NerveKeeper* a1)
{
    Guide3D* host = (Guide3D*)a1->mHost;
    if (al::isFirstStep(host)) al::startPaneGroupAnim(host, "Off", "Off", 0);
    if (rp::isView3DEnabled()) {
        al::setNerve((al::LiveActor*)host, &sGuide3DNrvOn);
        al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeSy3DVolumeTurnOn");
    }
}
