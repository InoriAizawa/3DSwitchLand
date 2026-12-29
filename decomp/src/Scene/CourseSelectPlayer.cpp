#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/CourseSelectPlayer.hpp"
#include "Types.hpp"

CourseSelectPlayer::CourseSelectPlayer(const char* name, s32 courseIndex, s32 courseInterval)
{
    mActor = NULL;
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mTargetTrans.x = sead::Vector3f::zero.x;
    mTargetTrans.y = y;
    mTargetTrans.z = z;
    mCourseIndex = courseIndex;
    f32 y2 = sead::Vector3f::zero.y;
    f32 z2 = sead::Vector3f::zero.z;
    mStartTrans.x = sead::Vector3f::zero.x;
    mStartTrans.y = y2;
    mStartTrans.z = z2;
    mRunStep = 0;
    mWaitActionName = "WaitCourseSelect";
    mDemoActionName = NULL;
    mPrevCourseIndex = courseIndex;
    mCourseInterval = courseInterval;
    mIsRunOn = false;
}
