#include "Item/ItemMoveParam.hpp"

#include "Item/ItemStateAppearTakeOutExeAppear.hpp"
#include "Item/ItemStateScale.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersTaskThread.hpp"

ItemMoveParam::ItemMoveParam()
{
    mGroundFriction = 0.9f;
    mGroundFrictionInWater = 0.9f;
    mAirFrictionInWater = 0.9f;
    mAccel = 0.8f;
    mGravityAccel = 1.75f;
    mAirFriction = 0.98f;
    mAccelInWater = 0.4f;
    mGravityAccelInWater = 1.2f;
}

ItemStateScale* rp::createItemScaleState()
{
    return (ItemStateScale*)new ItemStateScale(&sItemScaleParam);
}
