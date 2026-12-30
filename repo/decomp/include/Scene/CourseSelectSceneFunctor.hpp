#pragma once

#include "Types.hpp"

class CourseSelectScene;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class CourseSelectSceneFunctor
{
public:
    virtual void call(); // 0039C374 v00
    virtual al::FunctorBase* clone(); // 0039C334 v04

    CourseSelectScene* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};
