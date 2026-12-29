#pragma once

#include "Types.hpp"

struct S_003E2E48_4;
namespace nngx { class Program; }
namespace nngx { class ProgramState; }
namespace nngx { class Shader; }
namespace nngx { class ShaderBinary; }

// The shader programs, and the values of the registers that belong to a program, with a mask of the bytes that are used.
// 0x1774 bytes, as far as is known
class nngx::ProgramState
{
public:
    nngx::Program* mCurrentProgram; // 0
    S_003E2E48_4* unk4; // 4
    nngx::Program* mPrograms[512]; // 8
    nngx::Shader* mShaders[512]; // 808
    nngx::ShaderBinary* mShaderBinaries; // 1008
    s32 mRegisterValues[189]; // 100C
    s32 mDefaultRegisterValues[189]; // 1300
    u8 mRegisterMasks[189]; // 15F4
    u8 mDefaultRegisterMasks[189]; // 16B1
    u8 unk176E[0x2];
    s32 mLastFragmentOperationMode; // 1770
};
