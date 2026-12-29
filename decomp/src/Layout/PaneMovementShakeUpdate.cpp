#include "Item/ItemStockDirectorStock.hpp"
#include "Layout/PaneMovementShake.hpp"
#include "Layout/PaneMovementSpeedHistory.hpp"
#include "Layout/PhotoLayout.hpp"
#include "Library/Camera/CameraTargetPos.hpp"
#include "Library/Layout/PaneLocalTrans.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void PaneMovementShake::exeShake()
{
    sead::Vector3f vector2;
    sead::Vector3f reboundAccel;
    sead::Vector3f vector;
    sead::Vector3f newPaneTrans;
    s32 head;
    f32* speed;
    f32 y;
    vector.setMul(mOffset, mReboundRate);
    reboundAccel = vector;
    mVelocity.setSub(mVelocity, reboundAccel);
    mVelocity.setMul(mVelocity, mFriction);
    mOffset.setAdd(mOffset, mVelocity);
    f32 maxRadius = mMaxRadius;
    f32 speedSum = 0.0f;
    if (mOffset.x > maxRadius) {
        f32 x16 = mVelocity.x;
        mOffset.x = maxRadius;
        if (x16 > speedSum) x16 = speedSum;
        mVelocity.x = x16;
    }
    if (mOffset.x < -maxRadius) {
        f32 x17 = mVelocity.x;
        mOffset.x = -maxRadius;
        if (!(x17 > speedSum)) x17 = speedSum;
        mVelocity.x = x17;
    }
    if (mOffset.y > maxRadius) {
        y = mVelocity.y;
        mOffset.y = maxRadius;
        if (y > speedSum) y = speedSum;
        mVelocity.y = y;
    }
    if (mOffset.y < -maxRadius) {
        f32 y2 = mVelocity.y;
        mOffset.y = -maxRadius;
        if (!(y2 > speedSum)) y2 = speedSum;
        mVelocity.y = y2;
    }
    vector2.setAdd(mPaneTrans, mOffset);
    newPaneTrans = vector2;
    al::setPaneLocalTrans(mLayout, sead::SafeString(mPaneName), newPaneTrans);
    f32 x26 = mVelocity.x;
    f32 y3 = mVelocity.y;
    PaneMovementSpeedHistory* speedHistory = mSpeedHistory;
    f32 z = mVelocity.z;
    s32 num = speedHistory->mNum;
    s32 maxNum = speedHistory->mMaxNum;
    if (num < maxNum) {
        s32 newHead = speedHistory->mHead - 1;
        speedHistory->mHead = newHead;
        if (newHead < 0) speedHistory->mHead = maxNum - 1;
        speedHistory->mNum++;
        head = speedHistory->mHead;
        if (maxNum <= head) head -= maxNum;
    } else {
        if (num > 0) {
            num--;
            speedHistory->mNum = num;
        }
        if (num >= maxNum) goto L72;
        s32 newNum = num + 1;
        s32 newHead2 = speedHistory->mHead - 1;
        speedHistory->mHead = newHead2;
        if (newHead2 < 0) {
            newHead2 = maxNum - 1;
            speedHistory->mHead = newHead2;
        }
        speedHistory->mNum = newNum;
        head = newHead2;
        if (maxNum <= head) head = newHead2 - maxNum;
    }
    speedHistory->mSpeeds[head] = __builtin_sqrtf(x26 * x26 + y3 * y3 + z * z);
L72:;
    PaneMovementSpeedHistory* speedHistory2 = mSpeedHistory;
    s32 num2 = speedHistory2->mNum;
    if (num2 > 0) {
        f32* speeds = speedHistory2->mSpeeds;
        s32 i = 0;
        do {
            if ((u32)num2 <= (u32)i) {
                speed = speeds;
            } else {
                s32 maxNum2 = speedHistory2->mMaxNum;
                s32 speedIndex = speedHistory2->mHead + i;
                if (maxNum2 <= speedIndex) speedIndex -= maxNum2;
                speed = &speeds[speedIndex];
            }
            i++;
            speedSum = *speed + speedSum;
        } while (num2 > i);
        PhotoLayout* layout = mLayout;
        mIsSoundHeld = rp::tryHoldPaneMovementSound(layout ? &((al::IUseAudioKeeper&)*layout) : NULL, mSoundShake, speedSum / (f32)num2, (f32)mIsSoundHeld);
    }
}
