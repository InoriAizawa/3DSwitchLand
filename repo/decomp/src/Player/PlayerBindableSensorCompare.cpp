#include "Player/PlayerBindableSensorCompare.hpp"

#include "Math/Vector.hpp"
#include "Player/PlayerBindableSensor.hpp"
#include "Types.hpp"

void constructMatrix34f(sead::Matrix34f* mtx)
{

}

// The sensors that the player is deepest in come last.
s32 rp::comparePlayerBindableSensor(PlayerBindableSensor* a, PlayerBindableSensor* b)
{
    f32 depthA = a->mDepth;
    f32 depthB = b->mDepth;
    return depthA < depthB ? -1 : (depthA > depthB ? 1 : 0);
}
