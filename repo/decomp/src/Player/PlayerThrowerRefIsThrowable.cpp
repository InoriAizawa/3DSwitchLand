#include "Player/PlayerThrowerRefIsThrowable.hpp"

#include "Player/PlayerBoomerangThrower.hpp"
#include "Player/PlayerThrowObjPool.hpp"

bool PlayerFireBallThrowerRef::isThrowable()
{
    PlayerThrowObjPool* thrower = mThrower;
    return thrower->isEnableThrow();
}

bool PlayerBoomerangThrowerRef::isThrowable()
{
    PlayerBoomerangThrower* thrower = mThrower;
    return thrower->isThrowable();
}
