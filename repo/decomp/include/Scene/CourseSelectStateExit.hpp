#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"

class CourseSelectScene;
class ProductStageStartParam;

// 0x14 bytes
class CourseSelectStateExit : public al::NerveStateBase
{
public:
    CourseSelectStateExit(CourseSelectScene* scene, ProductStageStartParam* startParam); // 001B8994
    virtual void init(); // 001B8984 v0C
    void setEnterCourse(); // 001B8948
    void setEnterMysteryBox(); // 001B8954
    void setEnterDokan(); // 001B8960
    void setChangeWorld(); // 001B8930
    void setRunToWorld(); // 001B896C
    bool isPlayerStageIn(); // 0032EB24
    void setChangePlayer(); // 001B893C
    void setRunToNextWorld(); // 001B8978

    CourseSelectScene* mScene; // C
    ProductStageStartParam* mStartParam; // 10
};
