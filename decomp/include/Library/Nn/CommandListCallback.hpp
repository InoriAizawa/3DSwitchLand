#pragma once

#include "Raw.hpp"
#include "Types.hpp"

namespace al { class ByamlHeader; }

// What a file of keys and values starts with; its places are counted from here, and 0 stands for none.
// 0x10 bytes, as far as is known
class al::ByamlHeader
{
public:
    u16 mTag; // 0
    u16 mVersion; // 2
    s32 mKeyTableOffset; // 4
    s32 mStringTableOffset; // 8
    s32 mRootOffset; // C
};

void nngxEnableCmdlistCallback(s32 id); // 00105110
void nngxSetCmdlistCallback(void* callback); // 00105150
void nngxSetCmdlistParameteri(s32 name, s32 value); // 00105168
void nngxSetDisplayMode(s32 mode); // 001051A8
void initializeMainThread(); // 001051F0
void initializeFpu(); // 00105204
namespace nn { namespace os { s32 freeAutoStack(void* stack); } } // 00105210
void terminateProgram(s32 a0); // 00105238
void callTerminateHandler(); // 0010523C
namespace al { bool isValidByaml(u8* data); } // 00105274
