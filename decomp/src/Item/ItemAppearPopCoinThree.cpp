#include "Item/ItemAppearPopCoinThree.hpp"

#include "Item/CoinChargerStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void rp::appearPopCoinThree(al::LiveActor* actor, const sead::Vector3f& trans)
{
    sead::Vector3f* gravity = &al::getGravity(actor);
    rp::appearPopCoins(actor, al::getTrans(actor), *gravity, trans, 1.0f, 3, NULL);
}
