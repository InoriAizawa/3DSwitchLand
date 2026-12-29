#include "Library/Camera/CameraDirector.hpp"
#include "Types.hpp"

al::CameraDirector::CameraDirector()
{
    mStereoLevel = 1.0f;
    mLookAtCamera = NULL;
    mBaseLookAtCamera = NULL;
    mProjection = NULL;
    mStereoCamera = NULL;
    mDefaultVisionParam = NULL;
    mTicketHolder = NULL;
    mExceptionCamera = NULL;
    mSwitcher = NULL;
    mInterpole = NULL;
    mPropellerCamera = NULL;
    mDashAngleTuner = NULL;
    mRotator = NULL;
    mWaver = NULL;
    mCameraAreaUpdater = NULL;
    mIsCameraStarted = false;
    mIsRequestReset = false;
}
