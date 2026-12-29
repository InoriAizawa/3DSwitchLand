#include "Boss/KoopaMovePointSearch.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/WalkerVelocity.hpp"
#include "Input/PadHoldDown.hpp"
#include "Input/PadHoldUp.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/TreeAPlayerBinderNrvClimb.hpp"
#include "Library/Nerve/TreeAPlayerBinderNrvHang.hpp"
#include "Library/Nerve/TreeAPlayerBinderNrvJump.hpp"
#include "Library/Nerve/TreeAPlayerBinderNrvLand.hpp"
#include "MapObj/TreeA.hpp"
#include "MapObj/TreeAAppearItem.hpp"
#include "MapObj/TreeAParts.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/TreeAPlayerBinder.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"
#include "Util/PadHoldUtil.hpp"

void TreeAPlayerBinder::exeSlideDown()
{
    bool v = al::isFirstStep((al::IUseNerve*)this);
    if (v) {
        rp::startPuppetAction(mPuppet, sead::SafeString("SquarePoleFall"));
        mSlideSpeed = 17.0f;
    }
    bool isHoldDash = rp::isPadHoldDash(0);
    rp::setPuppetAnimRate(mPuppet, isHoldDash ? 1.5f : 1.0f);
    mSlideSpeed *= 0.99f;
    bool isDash = rp::isPadHoldDash(0);
    f32 slideStep = isDash ? mSlideSpeed * 1.5f : mSlideSpeed;
    bool isUpsideDown = rp::isActorUpsideDown(mTree);
    if (isUpsideDown) slideStep = -slideStep;
    mHeight -= slideStep;
    bool isHoldUp = rp::isPadHoldUp(0);
    if (isHoldUp) {
        al::setNerve((al::LiveActor*)this, &sTreeAPlayerBinderNrvClimb);
        return;
    }
    bool isHoldDown = rp::isPadHoldDown(0);
    if (!isHoldDown) {
        rp::setPuppetAnimRate(mPuppet, 1.0f);
        al::setNerve((al::LiveActor*)this, &sTreeAPlayerBinderNrvHang);
        return;
    }
    bool isTriggerJump = rp::isPadTriggerJump(0);
    if (isTriggerJump) {
        rp::setPuppetAnimRate(mPuppet, 1.0f);
        al::setNerve((al::LiveActor*)this, &sTreeAPlayerBinderNrvJump);
        return;
    }
    s32 height = bits(mHeight);
    if (height > 0x43FF0000) {
        mHeight = 510.0f;
        al::setNerve((al::LiveActor*)this, &sTreeAPlayerBinderNrvHandStandStart);
        return;
    }
    if (0x42A00000 <= height) return;
    mHeight = 80.0f;
    al::setNerve((al::LiveActor*)this, &sTreeAPlayerBinderNrvLand);
}
