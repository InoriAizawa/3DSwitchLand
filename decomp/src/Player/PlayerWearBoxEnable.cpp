#include "Player/PlayerWearBoxEnable.hpp"

#include "Enemy/HitSensor.hpp"
#include "Library/Collision/TriangleCode.hpp"
#include "Player/Triangle.hpp"
#include "Raw.hpp"
#include "Types.hpp"
#include "Util/FloorCodeUtil.hpp"

bool rp::isPlayerEnableWearBox(al::HitSensor* playerSensor)
{
    s32 wearBox = field<s32>(field<s32>(playerSensor->mParentActor, 0x74), 0xAC);
    return vcall<bool>(wearBox, 0x10);
}

bool al::isDamageFireFloor(const al::Triangle& triangle)
{
    s32 isFire;
    if (al::getFloorCode(triangle) != 2 && al::getFloor2Code(triangle) != 2) {
        isFire = 0;
    } else {
        isFire = 1;
    }
    return isFire;
}
