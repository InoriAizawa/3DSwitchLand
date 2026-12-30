#include "MapObj/Chain.hpp"

#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/ChainNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersCecBox.hpp"

void Chain::init(const al::ActorInitInfo& info)
{
    al::initActorWithArchiveName(this, info, mArchiveName, mSuffix);
    al::initNerve(this, &sChainNrvWait, 0);
    al::invalidateClipping(this);
    makeActorAppeared();
}

Chain::Chain(const sead::SafeString& name, const char* archiveName, const char* suffix)
    : al::MapObjActor(name)
{
    unk68 = 0;
    mArchiveName = archiveName;
    mSuffix = suffix;
}

void ChainNrvWait::execute(al::NerveKeeper* a1)
{
    Chain* host = (Chain*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::tryStartActionIfExist(host, "Wait");
}
