#include "Scene/CourseSelectScene.hpp"
#include "Stage/CourseType.hpp"
#include "Types.hpp"

bool CourseId::isKinopioHouseAlbum()
{
    s32 isAlbum;
    if (getCourseType() == cCourseType_KinopioHouseAlbum) {
        isAlbum = 1;
    } else {
        isAlbum = 0;
    }
    return isAlbum;
}
