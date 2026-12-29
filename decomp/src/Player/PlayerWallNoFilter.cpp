#include "Math/Vector.hpp"
#include "Player/PlayerWallNoFilter2.hpp"

bool PlayerWallNoFilter::isPass(const sead::Vector3f& normal)
{
    return true;
}
