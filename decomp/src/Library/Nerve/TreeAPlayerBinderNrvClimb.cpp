#include "Library/Nerve/TreeAPlayerBinderNrvClimb.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/WalkerVelocity.hpp"
#include "Input/PadHoldDown.hpp"
#include "Input/PadHoldUp.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/TreeAPlayerBinderNrvHang.hpp"
#include "Library/Nerve/TreeAPlayerBinderNrvJump.hpp"
#include "Library/Nerve/TreeAPlayerBinderNrvSlideDown.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/TreeA.hpp"
#include "MapObj/TreeAAppearItem.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/TreeAPlayerBinder.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"
#include "Util/PadHoldUtil.hpp"

void TreeAPlayerBinderNrvClimb::execute(al::NerveKeeper* a1)
{
    TreeAPlayerBinder* host = (TreeAPlayerBinder*)a1->mHost;
    bool v = al::isFirstStep((al::IUseNerve*)host);
    if (v) rp::startPuppetAction(host->mPuppet, sead::SafeString("SquarePoleClimb"));
    bool isHoldDash = rp::isPadHoldDash(0);
    rp::setPuppetAnimRate(host->mPuppet, !isHoldDash ? 1.0f : 1.5f);
    bool isDash = rp::isPadHoldDash(0);
    f32 climbStep = isDash ? 10.5f : 7.0f;
    bool isUpsideDown = rp::isActorUpsideDown(host->mTree);
    if (isUpsideDown) climbStep = -climbStep;
    host->mHeight = climbStep + host->mHeight;
    bool isHoldDown = rp::isPadHoldDown(0);
    if (isHoldDown) {
        al::setNerve((al::LiveActor*)host, &sTreeAPlayerBinderNrvSlideDown);
        return;
    }
    bool isHoldUp = rp::isPadHoldUp(0);
    if (!isHoldUp) {
        rp::setPuppetAnimRate(host->mPuppet, 1.0f);
        al::setNerve((al::LiveActor*)host, &sTreeAPlayerBinderNrvHang);
        return;
    }
    bool isTriggerJump = rp::isPadTriggerJump(0);
    if (isTriggerJump) {
        rp::setPuppetAnimRate(host->mPuppet, 1.0f);
        al::setNerve((al::LiveActor*)host, &sTreeAPlayerBinderNrvJump);
        return;
    }
    f32 height = host->mHeight;
    if (height <= 510.0f) {
        host->mHeight = height > 80.0f ? height : 80.0f;
        return;
    }
    host->mHeight = 510.0f;
    al::setNerve((al::LiveActor*)host, &sTreeAPlayerBinderNrvHandStandStart);
}
