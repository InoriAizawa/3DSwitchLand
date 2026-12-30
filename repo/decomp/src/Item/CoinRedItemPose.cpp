#include "Item/CoinRed.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Math/Vector.hpp"

sead::Quatf& CoinRed::getItemQuat()
{
    return mInitQuat;
}

sead::Vector3f& CoinRed::getItemTrans()
{
    return al::getTrans(this);
}
