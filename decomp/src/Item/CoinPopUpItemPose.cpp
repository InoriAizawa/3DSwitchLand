#include "Item/CoinPopUp.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Math/Vector.hpp"

sead::Quatf& CoinPopUp::getItemQuat()
{
    return mPoseQuat;
}

sead::Vector3f& CoinPopUp::getItemTrans()
{
    return al::getTrans(this);
}
