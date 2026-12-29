#include "Layout/ButtonPushNrvWait.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/ButtonPushNrvPush.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Raw.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"

void ButtonPushNrvWait::execute(al::NerveKeeper* a1)
{
    void* host = a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        s32 anim = field<s32>(host, 0x1C);
        vcall<void>(anim, 0x4, field<s32>(host, 0x24), 0);
    }
    s32 touch = field<s32>(host, 0x18);
    if (vcall<s32>(touch, 0x4) == 0) return;
    al::setNerve((al::LiveActor*)host, &sButtonPushNrvPush);
}
