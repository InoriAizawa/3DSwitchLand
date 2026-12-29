#pragma once

#include "Sequence/StageStartParam.hpp"
#include "Stage/CourseType.hpp"
#include "Types.hpp"

// Which course is to be played, by its world and its place in the world.
// 0x10 bytes
class ProductStageStartParam : public StageStartParam
{
public:
    ProductStageStartParam(); // 001A4EF8
    virtual const char* getStageName(); // 0032DFB4 v00
    virtual s32 getScenario(); // 0032DF9C v04
    virtual s32 getWorldIndex(); // 0032DFA4 v08
    virtual s32 getCourseIndex(); // 0032DFAC v0C
    virtual CourseType getCourseType(); // 00216EDC v10
    bool isLastCourse(); // 0032DF6C
    s32 getCollectCoinNum(s32 serialIndex); // 0026AD64
    bool isLastWorldLastCourse(); // 00257378
    void setWorldAndCourse(s32 worldIndex, s32 courseIndex); // 00257304
    s32 calcSerialIndex(); // 0026AF10
    s32 getScenario(s32 worldIndex, s32 courseIndex); // 002527D0
    const char* getStageName(s32 worldIndex, s32 courseIndex); // 0026AF78
    s32 getCourseNum(s32 worldIndex); // 0026AFB4
    CourseType getCourseType(s32 serialIndex); // 0026B0A4
    s32 calcSerialIndex(s32 worldIndex, s32 courseIndex); // 00265614
    void findWorldAndCourse(s32* worldIndex, s32* courseIndex, s32 serialIndex); // 0032E008
    void setCourse(s32 serialIndex); // 00257D88

    s32 mWorldIndex; // 4
    s32 mCourseIndex; // 8
    s32 mScenario; // C
};
