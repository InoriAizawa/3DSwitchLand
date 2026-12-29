#include "Library/Nerve/al__CameraVerticalAbsorberNrvFollowGround.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Camera/CameraVerticalAbsorber.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nerve/al__CameraVerticalAbsorberNrvAbsorb.hpp"
#include "Library/Nerve/al__CameraVerticalAbsorberNrvFollow.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"

void al::CameraVerticalAbsorberNrvFollowGround::execute(al::NerveKeeper* a1)
{
    al::CameraVerticalAbsorber* host = (al::CameraVerticalAbsorber*)a1->mHost;
    if (!al::isStep((al::IUseNerve*)host, 0x14)) return;
    if (!host->isNeedFollow()) {
        al::setNerve((al::LiveActor*)host, &sCameraVerticalAbsorberNrvAbsorb);
        return;
    }
    al::setNerve((al::LiveActor*)host, &sCameraVerticalAbsorberNrvFollow);
}
