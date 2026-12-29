#include "MapObj/SnowCoverGrass.hpp"

#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/PartsModel.hpp"
#include "Library/Nerve/SnowCoverGrassNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/Grass.hpp"
#include "System/SafeString.hpp"

SnowCoverGrass::SnowCoverGrass(const sead::SafeString& a1)
    : al::PartsModel(a1.cstr())
{
    al::initNerve(this, &sSnowCoverGrassNrvWait, 1);
}

void SnowCoverGrassNrvWait::execute(al::NerveKeeper* a1)
{

}
