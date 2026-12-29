#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

class CourseSelectBGNrvAppear;
namespace al { class LayoutActor; }

namespace al { s32 getPaneTexture(al::LayoutActor* layout, const sead::SafeString& paneName); } // 001E71B4

extern CourseSelectBGNrvAppear sCourseSelectBGNrvAppear;
