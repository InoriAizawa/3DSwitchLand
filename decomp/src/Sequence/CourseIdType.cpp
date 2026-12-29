#include "Scene/CourseSelectScene.hpp"
#include "Stage/CourseType.hpp"

bool CourseId::isKinopioHouse()
{
    CourseType courseType = getCourseType();
    return courseType == cCourseType_KinopioHousePresent || courseType == cCourseType_KinopioHouseAlbum ? 1 : 0;
}

bool CourseId::isKoopaCourse()
{
    CourseType courseType = getCourseType();
    return courseType != cCourseType_KoopaCastle && courseType != cCourseType_KoopaFortress && courseType != cCourseType_KoopaBattleShip ? 0 : 1;
}
