#pragma once

#include "Types.hpp"

class CourseList;
struct S_0026450C;

// 0x4 bytes, as far as is known
struct S_0026450C
{
    s32 unk0; // 0
};

namespace rp { s32 getBestTimeOfAllFiles(s32 courseIndex, s32* fileIndex); } // 0026450C
namespace rp { CourseList* getCourseList(); } // 002645A4

extern u8 data_003D9C0C[];
