#include "Layout/ButtonPushNrvPush.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/ButtonPushNrvWait.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Sound/SeActionTryStart.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Raw.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"

void ButtonPushNrvPush::execute(al::NerveKeeper* a1)
{
    void* host = a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        s32 anim = field<s32>(host, 0x1C);
        vcall<void>(anim, 0x4, (s32)"PushColor", 1);
        s32 anim2 = field<s32>(host, 0x1C);
        vcall<void>(anim2, 0x4, (s32)"Push", 0);
        al::tryStartSeByAction((al::IUseAudioKeeper*)((u8*)host + 0x8), "ButtonOn");
        al::setNerve((al::LiveActor*)host, &sButtonPushNrvWait);
    }
}
