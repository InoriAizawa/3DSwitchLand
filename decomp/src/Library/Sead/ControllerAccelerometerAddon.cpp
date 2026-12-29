#include "Library/Sead/ControllerAccelerometerAddon.hpp"

#include "Library/Sead/Controller.hpp"
#include "Library/Sead/ControllerAccelerometerAddonTypes.hpp"
#include "Library/Sead/ControllerMgr.hpp"
#include "Library/Sead/CtrController.hpp"
#include "Library/Sead/CtrDevice.hpp"
#include "Types.hpp"

bool sead::ControllerAccelerometerAddon::calc()
{
    sead::ControlDevice* controlDevice = mController->mMgr->getControlDevice(2);
    sead::CtrDevice* ctrDevice = sead::DynamicCast<sead::CtrDevice>(controlDevice);
    s32 isRead = ctrDevice->mReadFlags & 4;
    if (isRead != 0) {
        f32 accelerationX = ctrDevice->mAcceleration.x;
        f32 accelerationY = ctrDevice->mAcceleration.y;
        mAcceleration.z = ctrDevice->mAcceleration.z;
        mAcceleration.x = accelerationX;
        mAcceleration.y = accelerationY;
        isRead = 1;
        s32 rawY = (u16)ctrDevice->mAccelerometerStatus.mY;
        s32 rawZ = (u16)ctrDevice->mAccelerometerStatus.mZ;
        mRawX = (u16)ctrDevice->mAccelerometerStatus.mX;
        mRawY = rawY;
        mRawZ = rawZ;
    }
    mIsValid = isRead;
    return false;
}

sead::ControllerAccelerometerAddon::ControllerAccelerometerAddon(sead::Controller* controller)
{
    mListNode.mPrev = NULL;
    mController = controller;
    mListNode.mNext = NULL;
    mIsValid = false;
    mAcceleration.x = 0.0f;
    mAcceleration.y = 0.0f;
    mAcceleration.z = 0.0f;
    mId = 1;
    mRawX = 0;
    mRawY = 0;
    mRawZ = 0;
}
