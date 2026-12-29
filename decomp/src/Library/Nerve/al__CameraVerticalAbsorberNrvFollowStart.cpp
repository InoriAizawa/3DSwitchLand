#include "Library/Nerve/al__CameraVerticalAbsorberNrvFollowStart.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Camera/CameraVerticalAbsorber.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nerve/al__CameraVerticalAbsorberNrvAbsorb.hpp"
#include "Library/Nerve/al__CameraVerticalAbsorberNrvFollow.hpp"
#include "Library/Nerve/al__CameraVerticalAbsorberNrvFollowGround.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"
#include "Util/PlayerConditionUtil.hpp"

void al::CameraVerticalAbsorberNrvFollowStart::execute(al::NerveKeeper* a1)
{
    al::CameraVerticalAbsorber* host = (al::CameraVerticalAbsorber*)a1->mHost;
    if (rp::isPlayerOnGround()) {
        sead::Vector3f* playerTrans = &rp::getPlayerPos();
        f32 diffY = host->mPlayerHeight - playerTrans->y;
        if (!(diffY > 0.0f)) diffY = -diffY;
        if (diffY > 50.0f) {
            al::setNerve((al::LiveActor*)host, &sCameraVerticalAbsorberNrvFollowGround);
            return;
        }
    }
    if (!host->isNeedFollow()) {
        al::setNerve((al::LiveActor*)host, &sCameraVerticalAbsorberNrvAbsorb);
        return;
    }
    if (!al::isStep((al::IUseNerve*)host, 2)) return;
    al::setNerve((al::LiveActor*)host, &sCameraVerticalAbsorberNrvFollow);
}
