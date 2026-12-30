#include "MapObj/GeneratorBoxChild.hpp"

#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/GeneratorBoxChildNrvAppear.hpp"
#include "Library/Nerve/GeneratorBoxChildNrvTimeUp.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/GeneratorBox.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

void GeneratorBoxChild::appear()
{
    al::tryStartAction(this, "Appear");
    al::LiveActor::makeActorAppeared();
    al::setNerve(this, &sGeneratorBoxChildNrvAppear);
}

GeneratorBoxChild::GeneratorBoxChild(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mParent = NULL;
    mNextChild = NULL;
}

void GeneratorBoxChildNrvAppear::execute(al::NerveKeeper* a1)
{
    GeneratorBoxChildNrvTimeUp* generatorBoxChildNrvTimeUp;
    GeneratorBoxChild* host = (GeneratorBoxChild*)a1->mHost;
    if (!al::isActionEnd(host)) return;
    if (host->mParent->isInHurry()) {
        generatorBoxChildNrvTimeUp = &sGeneratorBoxChildNrvTimeUp;
    } else {
        generatorBoxChildNrvTimeUp = (GeneratorBoxChildNrvTimeUp*)&sGeneratorBoxChildNrvWait;
    }
    al::setNerve(host, generatorBoxChildNrvTimeUp);
}
