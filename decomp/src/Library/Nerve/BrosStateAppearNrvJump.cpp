#include "Library/Nerve/BrosStateAppearNrvJump.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/BrosStateAppear.hpp"
#include "Enemy/BrosStateAppearParam.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/BrosStateAppearNrvJumpEnd.hpp"
#include "Library/Nerve/KickStoneStateHoleNrvFall.hpp"
#include "Library/Nerve/NerveEaseIn.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void BrosStateAppearNrvJump::execute(al::NerveKeeper* a1)
{
    BrosStateAppear* host = (BrosStateAppear*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        al::showModel(host->mActor);
        al::tryStartAction(host->mActor, "Jump");
        al::tryStartAction(host->mWeapon, "Jump");
        if (host->unk28 <= 0.0f) {
            host->kill();
            return;
        }
    }
    f32 height = host->unk28;
    s32 jumpStep = toInt(height / *host->mParam->mFallSpeed);
    f32 offsetY = al::calcNerveEaseInValue((al::IUseNerve*)host, jumpStep, height, 0.0f);
    if (!host->mIsConnected) {
        al::getTransPtr(host->mActor)->y = host->mInitTrans.y + offsetY;
    } else {
        host->mConnectedTrans->y = host->mInitTrans.y + offsetY;
    }
    if (!al::isGreaterEqualStep((al::IUseNerve*)host, jumpStep)) return;
    al::setNerve((al::LiveActor*)host, &sBrosStateAppearNrvJumpEnd);
}
