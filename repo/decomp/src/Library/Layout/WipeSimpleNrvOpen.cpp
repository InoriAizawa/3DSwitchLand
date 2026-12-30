#include "Boss/PunpunStateBattleDamage.hpp"
#include "Layout/WipeRing.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutAnimatorIsAnimEnd.hpp"
#include "Library/Layout/WipeSimpleNrvOpenTypes.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void al::NrvWipeSimple::WipeSimpleNrvOpen::execute(al::NerveKeeper* a1)
{
    void* host = a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        if (field<s32>(host, 0x30) > 0) {
            f32 x5 = al::getLayoutAnimFrameMax((al::LayoutActor*)host);
            al::setLayoutAnimFrameRate((al::LayoutActor*)host, x5 / (f32)field<s32>(host, 0x30));
        } else {
            al::setLayoutAnimFrameRate((al::LayoutActor*)host, 1.0f);
        }
    }
    if (!al::isLayoutAnimEnd((al::LayoutActor*)host)) return;
    vcall<void>(host, 0x8);
}
