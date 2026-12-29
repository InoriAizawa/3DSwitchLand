#include "Library/MapObj/MapObjActor.hpp"
#include "Math/Vector.hpp"
#include "Scene/CourseSelectPlayer.hpp"
#include "Types.hpp"

f32 CourseSelectPlayer::calcCoursePos()
{
    sead::Vector3f* vector3f = &al::getTrans(mActor);
    return vector3f->x / (f32)mCourseInterval;
}

sead::Vector3f& CourseSelectPlayer::getTrans()
{
    return al::getTrans(mActor);
}
