#pragma once

#include "Raw.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

struct S_00103850_;
struct S_00103860;
struct S_00103860_;
struct S_001038A0;
struct S_001038A0_;
namespace nn { class Handle; }
namespace nn { namespace os { class FunctionArgument; } }

// 0x4 bytes, as far as is known
struct S_00103850_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00103860
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00103860_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001038A0
{
    s32 unk0; // 0
};

// 0x18 bytes, as far as is known
struct S_001038A0_
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    sead::ListNode* unk10; // 10
    u8 unk14; // 14
    u8 unk15[0x3];
};

// 0x4 bytes, as far as is known
class nn::os::FunctionArgument
{
public:
    u8 unk0[0x4];
};

namespace nn { namespace os { void copyFunctionArgument(nn::os::FunctionArgument* source, nn::os::FunctionArgument* destination); } } // 00103850
namespace nn { namespace os { void copyFunctionPointer(void** source, void** destination); } } // 00103860
namespace nn { namespace os { void invokeFunctionArgument(void* function, void** argument); } } // 00103870
namespace nn { namespace os { void invokeFunctionPointer(void* function, void** argument); } } // 0010387C
namespace nn { namespace os { void destroyFunctionArgument(); } } // 00103888
namespace nn { namespace os { void destroyFunctionPointer(); } } // 0010388C
namespace nn { namespace os { void spin(s32 count); } } // 00103890
namespace nn { namespace svc { s32 CreateThread(nn::Handle* out, s32 function, u32 arg, u32 stackTop, s32 priority, s32 processorId); } } // 001038A0
