#include "Library/Collision/KCollisionServerNormal.hpp"

#include "Library/Collision/CollisionObj.hpp"
#include "Library/Collision/KCollisionServerPrism.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

sead::Vector3f& al::KCollisionServer::getNormal(u32 index)
{
    return mHeader->mNormals[index];
}
