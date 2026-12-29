#include "Item/CoinCollectAppearBound.hpp"

#include "Item/CoinCollect.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/CoinCollectNrvBound.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Math/Vector.hpp"

void CoinCollect::appearBound(const sead::Vector3f& trans)
{
    al::invalidateClipping(this);
    al::setTrans(this, trans);
    appear();
    al::setNerve(this, &sCoinCollectNrvBound);
}
