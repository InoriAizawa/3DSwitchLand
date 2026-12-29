#include "Math/Vector.hpp"
#include "Player/Triangle.hpp"

sead::Vector3f& al::Triangle::getFaceNormal()
{
    return mNormals[0];
}
