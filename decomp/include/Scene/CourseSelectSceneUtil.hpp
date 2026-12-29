#pragma once

#include "Types.hpp"

class ProductStageStartParam;

bool isExistCourseLock(s32 serialIndex); // 00194AD4
bool isKoopaMiniature(const char* miniatureName); // 00194B40
namespace rp { bool isNeedStretchPath(ProductStageStartParam* startParam, s32 serialIndex); } // 00194BF8
