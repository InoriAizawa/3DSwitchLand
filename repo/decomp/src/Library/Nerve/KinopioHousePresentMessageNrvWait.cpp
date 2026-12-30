#include "Library/Nerve/KinopioHousePresentMessageNrvWait.hpp"

#include "Item/CoinChargerStart.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/KinopioHousePresentMessageNrvStartPuppet.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Scene/KinopioHousePresentMessage.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"

void KinopioHousePresentMessageNrvWait::execute(al::NerveKeeper* a1)
{
    KinopioHousePresentMessage* host = (KinopioHousePresentMessage*)a1->mHost;
    if (!al::isInAreaObj("PresentMessageArea", rp::getPlayerPos())) return;
    al::setNerve((al::LiveActor*)host, &sKinopioHousePresentMessageNrvStartPuppet);
}
