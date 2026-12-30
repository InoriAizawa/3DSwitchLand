#pragma once

#include "Library/Scene/ISceneObjTypes.hpp"
#include "Types.hpp"

// 0x8 bytes
class CourseSelectWorldIndex : public al::ISceneObj
{
public:
    CourseSelectWorldIndex(s32 worldIndex); // 001A69D8

    s32 mWorldIndex; // 4
};
