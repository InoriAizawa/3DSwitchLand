#include "Library/Nerve/TreeAPlayerBinderNrvHandStandEnd.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/WalkerVelocity.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/TreeAPlayerBinderNrvClimb.hpp"
#include "Library/Nerve/TreeAPlayerBinderNrvHang.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Stage/StageSwitchTryOn.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/TreeAPlayerBinder.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void TreeAPlayerBinderNrvHandStandEnd::execute(al::NerveKeeper* a1)
{
    TreeAPlayerBinder* host = (TreeAPlayerBinder*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) rp::startPuppetAction(host->mPuppet, sead::SafeString("TreeHandStandEnd"));
    f32 height = 510.0f;
    if (!rp::isPuppetActionEnd(host->mPuppet)) {
        f32 animFrame = rp::getPuppetAnimFrame(host->mPuppet);
        height = height + (1.0f - animFrame / rp::getPuppetAnimFrameMax(host->mPuppet)) * 30.0f;
    } else {
        al::setNerve((al::LiveActor*)host, &sTreeAPlayerBinderNrvHang);
    }
    host->mHeight = height;
}
