#include "Player/PlayerCollisionPartsMtxGetter.hpp"

#include "Enemy/BombHei.hpp"
#include "Math/Vector.hpp"

sead::Matrix34f& PlayerCollisionPartsMtxGetter::getBaseMtx(al::CollisionParts* parts)
{
    return parts->mBaseMtx;
}

sead::Matrix34f& PlayerCollisionPartsMtxGetter::getPrevBaseMtx(al::CollisionParts* parts)
{
    return parts->mPrevBaseMtx;
}

bool PlayerCollisionPartsMtxGetter::isValid(al::CollisionParts* parts)
{
    return parts ? parts->mIsValid : 0;
}
