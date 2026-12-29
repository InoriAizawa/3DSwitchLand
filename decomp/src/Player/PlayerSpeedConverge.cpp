#include "Player/PlayerSpeedConverge.hpp"

#include "Types.hpp"

f32 rp::convergeSpeed(f32 speed, f32 target, f32 step)
{
    f32 x = speed;
    if (!(x > target)) {
        if (!(x < target)) return speed;
        speed += step;
        if (!(speed > target)) return speed;
    } else {
        speed -= step;
        if (!(speed < target)) return speed;
    }
    speed = target;
    return speed;
}
