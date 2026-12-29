#pragma once

#include "Types.hpp"

class CourseRoadNrvHide;
struct S_0026AD38;
struct S_0026AD50_0;
struct S_0026AD50_0_0;
struct S_0026AD50_0_0_0;
namespace al { class LiveActor; }

// 0x4 bytes, as far as is known
struct S_0026AD38
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0026AD50_0
{
    S_0026AD50_0_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0026AD50_0_0
{
    S_0026AD50_0_0_0* unk0; // 0
};

// 0x9 bytes, as far as is known
struct S_0026AD50_0_0_0
{
    u8 unk0[0x8];
    s8 unk8; // 8
};

namespace al { void setScaleX(al::LiveActor* actor, f32 scaleX); } // 001EC6B4
bool isLastWorld(s32 worldIndex); // 0026AD28

extern CourseRoadNrvHide sCourseRoadNrvHide;
