#include "Library/Nerve/SamboHeadNrvBrake.hpp"

#include "Enemy/SamboHead.hpp"
#include "Enemy/SamboHeadMoveRail.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/StaffRollLayoutHolder.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Sound/SeHoldByName.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Types.hpp"

void SamboHeadNrvBrake::execute(al::NerveKeeper* a1)
{
    SamboHead* host = (SamboHead*)a1->mHost;
    s32 v = al::getNerveStep(host);
    al::moveSyncRail(host, (f32)(0xF - v) * 0.06666667f * host->mMoveSpeed);
    if (!al::isGreaterEqualStep(host, 0xF)) {
        al::holdSeByName(&((al::IUseAudioKeeper&)*host), "SeEmLvSamboMove", 2);
        return;
    }
    al::setNerve(host, &sSamboHeadNrvTurnWait);
}
