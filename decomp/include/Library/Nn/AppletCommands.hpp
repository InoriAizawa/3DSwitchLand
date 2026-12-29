#pragma once

#include "Types.hpp"

struct S_00296D84;
struct S_00296E38;
struct S_00296E38_;
struct S_00296E38__;
namespace nn { namespace applet { class CaptureBufferInfo; } }

// 0x8 bytes, as far as is known
struct S_00296E38
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x10 bytes, as far as is known
struct S_00296D84
{
    u8 unk0[0x10];
};

// 0xc bytes, as far as is known
struct S_00296E38_
{
    u8 unk0; // 0
    u8 unk1[0x3];
    u8 unk4; // 4
    u8 unk5[0x3];
    u8 unk8; // 8
    u8 unk9[0x3];
};

// 0x4 bytes, as far as is known
struct S_00296E38__
{
    s32 unk0; // 0
};

namespace nn { namespace applet { void prepareToStartSystemAppletImpl(); } } // 00296CF8
namespace nn { namespace applet { void startSystemAppletImpl(); } } // 00296D08
namespace nn { namespace applet { void prepareToStartLibraryAppletImpl(); } } // 00296D28
namespace nn { namespace applet { void startLibraryAppletImpl(); } } // 00296D38
namespace nn { namespace applet { void preloadLibraryAppletImpl(); } } // 00296D58
namespace nn { namespace applet { s32 wrap(void* out, void* in, s32 inSize, s32 nonceOffset, s32 nonceSize); } } // 00296D84
namespace nn { namespace applet { s32 ipcGetAppletInfo(s32 appletId, u64* programId, u8* mediaType, u8* isRegistered, u8* isLoaded, s32* attributes); } } // 00296E38
namespace nn { namespace applet { s32 ipcJumpToHomeMenu(void* parameter, s32 parameterSize, s32 handle); } } // 00296EAC
namespace nn { namespace applet { s32 ipcStartSystemApplet(s32 appletId, void* parameter, s32 parameterSize, s32 handle); } } // 00296EFC
namespace nn { namespace applet { s32 ipcStartLibraryApplet(s32 appletId, void* parameter, s32 parameterSize, s32 handle); } } // 00296F48
namespace nn { namespace applet { s32 ipcPreloadLibraryApplet(s32 appletId); } } // 00296F94
namespace nn { namespace applet { s32 ipcSendCaptureBufferInfo(nn::applet::CaptureBufferInfo* info, s32 size); } } // 00296FCC
namespace nn { namespace applet { void prepareToJumpToHomeMenuImpl(); } } // 00297018
namespace nn { namespace applet { s32 ipcPrepareToJumpToHomeMenu(); } } // 0029701C
namespace nn { namespace applet { s32 ipcPrepareToStartSystemApplet(s32 appletId); } } // 0029704C
namespace nn { namespace applet { s32 ipcPrepareToStartLibraryApplet(s32 appletId); } } // 00297084
namespace nn { namespace applet { s32 ipcWrap(void* out, void* in, s32 outSize, s32 inSize, s32 nonceOffset, s32 nonceSize); } } // 002970BC
namespace nn { namespace applet { s32 ipcUnwrap(void* out, void* in, s32 outSize, s32 inSize, s32 nonceOffset, s32 nonceSize); } } // 00297120
namespace nn { namespace applet { s32 unwrap(void* out, void* in, s32 inSize, s32 nonceOffset, s32 nonceSize); } } // 00297184

extern s32 sAptSession;
