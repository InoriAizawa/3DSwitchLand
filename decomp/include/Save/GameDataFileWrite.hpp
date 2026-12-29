#pragma once

#include "Types.hpp"

class CourseSelectPlayerNrvHide;
struct S_002518E4;

// 0x34 bytes, as far as is known
struct S_002518E4
{
    u8 unk0[0x2c];
    u8 unk2C; // 2C
    u8 unk2D[0x3];
    s32 unk30; // 30
};

namespace rp { void startSaveDataSaveShowCompleted(const char* messageLabel); } // 00251954
namespace rp { void setCurrentCourseIndex(s32 courseIndex); } // 00251988

extern CourseSelectPlayerNrvHide sCourseSelectPlayerNrvHide;
