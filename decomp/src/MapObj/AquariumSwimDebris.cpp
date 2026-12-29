#include "MapObj/AquariumSwimDebris.hpp"

#include "Library/Area/AreaObj.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NrvAquariumSwimDebris__AquariumSwimDebrisNrvAppear.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "MapObj/AquariumSwimDebrisTypes.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void AquariumSwimDebris::init(const al::ActorInitInfo& info)
{
    al::initActorWithArchiveName(this, info, "AquariumSwimDebris", NULL);
    al::initNerve(this, &sAquariumSwimDebrisNrvAppear, 1);
    al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info);
    al::trySyncStageSwitchAppear(this);
}

AquariumSwimDebris::AquariumSwimDebris(const sead::SafeString& a1)
    : al::MapObjActor(a1)
{

}

void NrvAquariumSwimDebris::AquariumSwimDebrisNrvAppear::execute(al::NerveKeeper* a1)
{
    AquariumSwimDebris* host = (AquariumSwimDebris*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::startHitReaction(host, "\217\157\214\273" /* 出現 */);
}
