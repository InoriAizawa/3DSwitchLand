#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/ChainNrvBreak.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "MapObj/Chain.hpp"
#include "Math/Vector.hpp"
#include "System/StaticInitializersCecBox.hpp"

void Chain::startBreak(const sead::Vector3f& velocity)
{
    al::setVelocity(this, velocity);
    al::setNerve(this, &sChainNrvBreak);
    al::invalidateClipping(this);
}
