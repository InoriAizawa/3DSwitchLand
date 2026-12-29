#pragma once

#include "Types.hpp"

namespace al { class CollisionParts; }
namespace al { class HitSensor; }

// 0x8 bytes
class PlayerCollisionPartsMsgSender
{
public:
    PlayerCollisionPartsMsgSender(al::HitSensor* sensor); // 001BAF94
    virtual bool send(al::CollisionParts* parts, s32 type); // 001BAEAC v00

    al::HitSensor* mSensor; // 4
};
