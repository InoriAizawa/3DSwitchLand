#include "Player/PlayerTrampleMsg.hpp"

#include "Enemy/HitSensor.hpp"
#include "Library/Collision/CollisionPolygon.hpp"
#include "Types.hpp"

bool rp::isMsgPlayerTrample(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    if ((s32)msg != 1) return false;
    return rp::isTrampleSensor(other, self);
}
