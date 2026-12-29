#include "Library/Nerve/TreeAPlayerBinderNrvHang.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Input/PadHoldDown.hpp"
#include "Input/PadHoldUp.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/DualWipe.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PatapataWingWarperNrvEnd.hpp"
#include "Library/Nerve/TreeAPlayerBinderNrvClimb.hpp"
#include "Library/Nerve/TreeAPlayerBinderNrvJump.hpp"
#include "Library/Nerve/TreeAPlayerBinderNrvSlideDown.hpp"
#include "Library/Nerve/TreeAPlayerBinderNrvTurn.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/TreeAPlayerBinder.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersTaskThread.hpp"

void TreeAPlayerBinderNrvHang::execute(al::NerveKeeper* a1)
{
    sead::Vector3f velocity;
    TreeAPlayerBinder* host = (TreeAPlayerBinder*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        rp::startPuppetAction(host->mPuppet, sead::SafeString("TreeWait"));
        velocity.x = 0.0f;
        velocity.y = 0.0f;
        velocity.z = 0.0f;
        rp::setPuppetVelocity(host->mPuppet, velocity);
    }
    if (rp::isPadHoldUp(0)) {
        al::setNerve((al::LiveActor*)host, &sTreeAPlayerBinderNrvClimb);
        return;
    }
    if (rp::isPadHoldDown(0)) {
        al::setNerve((al::LiveActor*)host, &sTreeAPlayerBinderNrvSlideDown);
        return;
    }
    if (rp::isPadTriggerJump(0)) {
        al::setNerve((al::LiveActor*)host, &sTreeAPlayerBinderNrvJump);
        return;
    }
    if (!rp::isPadHoldLeft(0) && !rp::isPadHoldRight(0)) return;
    al::setNerve((al::LiveActor*)host, &sTreeAPlayerBinderNrvTurn);
}
