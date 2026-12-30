#pragma once

#include "Types.hpp"

class CourseId;
namespace al { class HitSensor; }
namespace al { class LayoutActor; }

namespace rp { bool isMsgTailAttackInHeight(u32 msg, al::HitSensor* other, al::HitSensor* self); } // 002D10CC
namespace rp { void setPaneWorldCourseText(al::LayoutActor* layout, const char* paneName, const CourseId& courseId); } // 002D113C
