#include "Player/PlayerCollision.hpp"
#include "Player/PlayerCollisionSizeChanger.hpp"

void PlayerCollisionSizeChanger::changeSmall()
{
    mIsSmall = true;
    PlayerCollision* collision = mCollision;
    collision->setSmallBody();
}

void PlayerCollisionSizeChanger::changeNormal()
{
    bool isSquat = mIsSquat;
    mIsSmall = false;
    if (isSquat) return;
    PlayerCollision* collision = mCollision;
    collision->resetSmallBody();
}

void PlayerCollisionSizeChanger::startSquat()
{
    mIsSquat = true;
    PlayerCollision* collision = mCollision;
    collision->setSmallBody();
}

void PlayerCollisionSizeChanger::endSquat()
{
    bool isSmall = mIsSmall;
    mIsSquat = false;
    if (isSmall) return;
    PlayerCollision* collision = mCollision;
    collision->resetSmallBody();
}

PlayerCollisionSizeChanger::PlayerCollisionSizeChanger(PlayerCollision* collision)
{
    mIsSmall = false;
    mIsSquat = false;
    mCollision = collision;
}

bool PlayerCollisionSizeChanger::isSmall()
{
    bool isSquat;
    if (!mIsSmall) {
        isSquat = mIsSquat;
        if (!isSquat) return isSquat;
    }
    isSquat = true;
    return isSquat;
}
