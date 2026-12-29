#pragma once

#include "Raw.hpp"
#include "Types.hpp"

struct S_002478D0;
struct S_002478D0_;
namespace nngx { class ProgramState; }

// 0x4 bytes, as far as is known
struct S_002478D0_
{
    s32 unk0; // 0
};

// 0xc bytes, as far as is known
struct S_002478D0
{
    u8 unk0[0x4];
    s32 unk4; // 4
    s32 unk8; // 8
};

void glBindAttribLocation(s32 program, s32 index, const char* name); // 002476C4
void glAttachShader(s32 program, s32 shader); // 00247810
void glShaderBinary(s32 num, s32* shaders, s32 format, void* data, s32 size); // 002478D0
s32 glCreateShader(s32 type); // 00248A40
s32 glCreateProgram(); // 00248B84

extern nngx::ProgramState* sProgramState;
