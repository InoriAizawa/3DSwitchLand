#include "Math/Vector.hpp"
#include "Player/PlayerCollision.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerGroundSpeedAverage.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerProperty.hpp"
#include "Player/PuppetControl.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Types.hpp"

void PlayerGroundSpeedAverage::reset()
{
    mSpeedNum = 0;
    mIndex = 0;
}

void PlayerGroundSpeedAverage::update()
{
    sead::Vector3f vector;
    PlayerCollision* collision = mCollision;
    if (collision->isOnGround()) {
        PlayerProperty* property = mProperty;
        al::verticalizeVec(&vector, property->mOppositeGravity, property->mVelocity);
        f32 x9 = vector.x;
        f32 y = vector.y;
        f32 z = vector.z;
        u32 index = mIndex;
        mIndex = (s32)index + 1;
        mSpeeds[index] = __builtin_sqrtf(x9 * x9 + y * y + z * z);
        if (mIndex >= 0x1E) mIndex = 0;
        u32 speedNum = mSpeedNum;
        if (speedNum < 0x1E) mSpeedNum = (s32)speedNum + 1;
    }
    PlayerConst* playerConst = rp::getPlayerConst();
    s32 groundSpeedAverageFrame = playerConst->getGroundSpeedAverageFrame();
    s32 v2 = (groundSpeedAverageFrame << 1) - mSpeedNum;
    s32 v3 = v2;
    if (v2 < 1) {
        v3 = 1;
    } else if (groundSpeedAverageFrame < v3) {
        v3 = groundSpeedAverageFrame;
    }
    s32 sumNum = mSpeedNum;
    f32 speedSum = 0.0f;
    s32 averageNum = v3;
    if (v3 < sumNum) sumNum = averageNum;
    mAverage = speedSum;
    s32 i = 1;
    if (sumNum >= 1) {
        do {
            s32 speedIndex = modi((s32)(mIndex - i) + 0x1E, 0x1E);
            f32 speeds = mSpeeds[speedIndex];
            i++;
            speedSum = mAverage + speeds;
            mAverage = speedSum;
        } while (sumNum >= i);
    }
    mAverage = speedSum / (f32)averageNum;
}

PlayerGroundSpeedAverage::PlayerGroundSpeedAverage()
{
    mProperty = NULL;
    mCollision = NULL;
    mIndex = 0;
    mSpeedNum = 0;
    mAverage = 0.0f;
}

f32 PlayerGroundSpeedAverage::getAverage()
{
    return mAverage;
}
