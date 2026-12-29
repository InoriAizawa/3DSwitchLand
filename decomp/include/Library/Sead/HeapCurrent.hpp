#pragma once

#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_00292AAC_24;
struct S_0029304C;
namespace al { class SystemKit; }
namespace nn { namespace os { class CriticalSection; } }

// 0x20 bytes, as far as is known
struct S_00292AAC_24
{
    u8 unk0; // 0
    u8 unk1[0x1e];
    u8 unk1F; // 1F
};

// 0x4 bytes, as far as is known
struct S_0029304C
{
    s32 unk0; // 0
};

void copyMemory(void* dst, void* src, u32 size); // 0029234C
void moveMemory(void* dst, void* src, u32 size); // 002926D4
namespace alProjectInterface { al::SystemKit* getSystemKit(); } // 00292D08
sead::Heap* create(u32 size, const sead::SafeString& name, sead::Heap* parent, s32 direction, bool isLockEnabled); // 00292E24
namespace nn { namespace srv { s32 initialize(); } } // 00292EFC
namespace nn { namespace svc { s32 ControlMemory(u32* outAddress, u32 address, u32 sourceAddress, u32 size, u32 operation, u32 permission); } } // 0029304C
namespace nn { namespace os { u32 getDeviceMemorySize(); } } // 00293070
namespace nn { namespace applet { void enableSleep(bool checksShell); } } // 0029314C
namespace nn { namespace applet { s32 closeApplication(void* parameter, u32 parameterSize, s32 handle); } } // 0029316C
namespace nn { namespace applet { bool isOrderedToClose(); } } // 0029321C
namespace nn { namespace applet { bool isExpectedToCloseApplication(); } } // 0029322C
namespace al { void createPlayerResourceCategory(const sead::SafeString& name); } // 0029323C
namespace al { sead::Heap* getStationed2ndHeap(); } // 00293280
namespace al { sead::Heap* getStationedHeap(); } // 00293294

extern u32 sDeviceMemorySize;
extern bool sIsExpectedToCloseApplication;
extern bool sIsOrderedToClose;
extern bool sCancelsPreload;
extern void* sCloseParameter;
extern u32 sCloseParameterSize;
extern s32* sCloseHandle;
extern s32 sSrvInitializeCount;
extern nn::os::CriticalSection sSrvLock;
extern s32 sSrvLockCount;
