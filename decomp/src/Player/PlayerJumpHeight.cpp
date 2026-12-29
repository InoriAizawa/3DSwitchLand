#include "Player/PlayerProperty.hpp"

#include "Math/Vector.hpp"
#include "Player/PlayerJumpHeight.hpp"
#include "Types.hpp"

void PlayerJumpHeight::start()
{
    mIsActive = true;
    PlayerProperty* property = mProperty;
    f32 y = property->mPosition.y;
    f32 z = property->mPosition.z;
    mPrevPos.x = property->mPosition.x;
    mPrevPos.y = y;
    mPrevPos.z = z;
    mHeight = 10.0f;
}

void PlayerJumpHeight::end()
{
    mIsActive = false;
}

void PlayerJumpHeight::update()
{
    sead::Vector3f move;
    if (mIsActive) {
        move.setSub(mProperty->mPosition, mPrevPos);
        PlayerProperty* property = mProperty;
        f32 x5 = move.x;
        f32 y = move.y;
        f32 z = move.z;
        f32 x6 = property->mPosition.x;
        f32 y2 = property->mPosition.y;
        mPrevPos.z = property->mPosition.z;
        mPrevPos.x = x6;
        mPrevPos.y = y2;
        sead::Vector3f* upVec = &mProperty->mOppositeGravity;
        f32 height = x5 * upVec->x + y * upVec->y + z * upVec->z + mHeight;
        mHeight = height;
        if (0.0f > height) mIsActive = false;
    }
}

PlayerJumpHeight::PlayerJumpHeight(PlayerProperty* property)
{
    mIsActive = false;
    mProperty = property;
    mPrevPos = *&sead::Vector3f::zero;
    mHeight = 0.0f;
}
