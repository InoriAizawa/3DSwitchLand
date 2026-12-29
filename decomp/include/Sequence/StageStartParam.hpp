#pragma once

#include "Stage/CourseType.hpp"
#include "Types.hpp"

struct S_C_003CB3B8_0;
class StageStartParam;

// 0x14 bytes, as far as is known
struct S_C_003CB3B8_0
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
};

// What the next stage is started with.
// 0x4 bytes, as far as is known
class StageStartParam
{
public:
    StageStartParam(); // 00166AEC
    virtual const char* getStageName(); // 00329474 v00
    virtual s32 getScenario(); // 0032945C v04
    virtual s32 getWorldIndex(); // 00329464 v08
    virtual s32 getCourseIndex(); // 0032946C v0C
    virtual CourseType getCourseType(); // 00329454 v10
    virtual s32 vf14() { return 0; } // never called: not in the game, v14
    virtual s32 vf18() { return 0; } // never called: not in the game, v18
    virtual s32 vf1C(); // 00329480 v1C

};
