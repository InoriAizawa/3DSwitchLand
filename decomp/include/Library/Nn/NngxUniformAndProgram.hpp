#pragma once

#include "Raw.hpp"
#include "Types.hpp"

class C_003A2AA0;
class C_003A2AD0;

void glUniform3i(s32 location, s32 x, s32 y, s32 z); // 0024558C
void glUniform1i(s32 location, s32 x); // 002455B0
void glUniform4f(s32 location, f32 x, f32 y, f32 z, f32 w); // 002455CC
s32 glGetUniformLocation(s32 program, const char* name); // 00245608
s32 glGetAttribLocation(s32 program, const char* name); // 00245748
void glTexImage1D(s32 target, s32 level, s32 internalFormat, s32 width, s32 border, s32 format, s32 type, void* data); // 002457F0
void glUseProgram(s32 program); // 0024589C
void glLinkProgram(s32 program); // 00245D48

extern C_003A2AA0 data_003E2B38;
extern C_003A2AD0 data_003E2B44;
