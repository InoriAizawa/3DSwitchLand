#include "Library/Nerve/KinopioHousePresentMessageNrvStartPuppet.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/WipeHolderCloseEndSoftReset.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Math/QuatAxes.hpp"
#include "Library/Nerve/KinopioHousePresentMessageNrvMessage.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Scene/KinopioHousePresentMessage.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"

void KinopioHousePresentMessageNrvStartPuppet::execute(al::NerveKeeper* a1)
{
    KinopioHousePresentMessage* host = (KinopioHousePresentMessage*)a1->mHost;
    if (rp::isPlayerBindAction() || !rp::tryStartPuppet(&host->mPuppet)) return;
    al::setNerve((al::LiveActor*)host, &sKinopioHousePresentMessageNrvMessage);
}
