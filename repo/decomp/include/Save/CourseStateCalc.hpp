#pragma once

#include "Scene/CourseState.hpp"
#include "Types.hpp"

bool isNextRoadOpen(s32 courseIndex); // 00260778
bool isPrevRoadOpen(s32 courseIndex); // 002607EC
void calcCourseState(CourseState* state, s32 serialIndex); // 00260858
